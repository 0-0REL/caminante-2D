#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <EEPROM.h>

const char* AP_SSID = "ESP01S_Dado";
const char* AP_PASS = "12345678";
const uint16_t TCP_PORT = 5000;
const int PIN_LED = 2; // LED integrado (lógica invertida)

struct Config {
  uint32_t magic;
  uint32_t intervaloMs;
  uint32_t iteraciones;
  uint8_t velAvance;
  uint8_t velGiro;
};

const uint32_t CONFIG_MAGIC = 0xDA000002; // Nueva versión de estructura
const uint32_t INTERVALO_MIN = 50;
const uint32_t INTERVALO_MAX = 60000;

Config config;

ESP8266WebServer webServer(80);
WiFiServer tcpServer(TCP_PORT);
WiFiClient tcpClient;

bool corriendo = false;
unsigned long ultimoEnvio = 0;
uint32_t iteracionActual = 0;
int ultimoDado = -1;

// HTML mínimo sin estilos innecesarios
const char HTML_PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="es">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>ESP-01S Control</title>
</head>
<body>
  <h3>ESP-01S Dado</h3>
  <p>Estado: <b id="est">Detenido</b> | Dado: <b id="dado">-</b> | Iteracion: <span id="it">0</span>/<span id="tot">10</span></p>
  <button id="btnToggle" onclick="toggle()">Iniciar</button>
  <hr>
  <p>Iteraciones: <input type="number" id="iter" min="1" max="10000" value="10"> <button onclick="setParam('iter', document.getElementById('iter').value)">Aplicar</button></p>
  <p>Frecuencia (ms): <input type="number" id="ms" min="50" max="60000" value="500"> <button onclick="setParam('ms', document.getElementById('ms').value)">Aplicar</button></p>
  <p>Vel. Avance (0-255): <input type="number" id="va" min="0" max="255" value="50" onchange="setParam('va', this.value)"> <button onclick="setParam('va', document.getElementById('va').value)">Aplicar</button></p>
  <p>Vel. Giro (0-255): <input type="number" id="vg" min="0" max="255" value="70" onchange="setParam('vg', this.value)"> <button onclick="setParam('vg', document.getElementById('vg').value)">Aplicar</button></p>
  <p id="msg"></p>
  <script>
    let init = false;
    async function actualizar() {
      try {
        const r = await fetch('/estado');
        const d = await r.json();
        document.getElementById('est').textContent = d.corriendo ? 'Corriendo' : 'Detenido';
        document.getElementById('dado').textContent = d.dado >= 0 ? d.dado : '-';
        document.getElementById('it').textContent = d.it;
        document.getElementById('tot').textContent = d.iter;
        document.getElementById('btnToggle').textContent = d.corriendo ? 'Parar' : 'Iniciar';
        if (!init) {
          document.getElementById('iter').value = d.iter;
          document.getElementById('ms').value = d.ms;
          document.getElementById('va').value = d.va;
          document.getElementById('vg').value = d.vg;
          init = true;
        }
      } catch (e) {}
    }
    async function toggle() {
      const r = await fetch('/toggle');
      document.getElementById('msg').textContent = await r.text();
      actualizar();
    }
    async function setParam(k, v) {
      const r = await fetch('/config?' + k + '=' + encodeURIComponent(v));
      document.getElementById('msg').textContent = await r.text();
      actualizar();
    }
    setInterval(actualizar, 300);
    actualizar();
  </script>
</body>
</html>
)rawliteral";

void guardarEEPROM() {
  EEPROM.put(0, config);
  EEPROM.commit();
}

void cargarConfig() {
  EEPROM.begin(sizeof(Config));
  EEPROM.get(0, config);
  if (config.magic != CONFIG_MAGIC ||
      config.intervaloMs < INTERVALO_MIN ||
      config.intervaloMs > INTERVALO_MAX ||
      config.iteraciones < 1) {
    config.magic = CONFIG_MAGIC;
    config.intervaloMs = 500;
    config.iteraciones = 10;
    config.velAvance = 50;
    config.velGiro = 70;
    guardarEEPROM();
  }
}

void enviarParo() {
  corriendo = false;
  digitalWrite(PIN_LED, HIGH); // LED apagado

  // Señal de paro al Arduino (Serial) y a Python (Wi-Fi)
  Serial.println("P");
  if (tcpClient && tcpClient.connected()) {
    tcpClient.println("P");
  }
}

void iniciarCiclo() {
  iteracionActual = 0;
  ultimoDado = -1;
  corriendo = true;

  // Sincronizar velocidades y enviar señal de arranque al Arduino
  Serial.print("A");
  Serial.println(config.velAvance);
  Serial.print("G");
  Serial.println(config.velGiro);
  Serial.println("S");

  // Fuerza que la primera tirada ocurra de inmediato
  ultimoEnvio = millis() - config.intervaloMs;
}

void handleRoot() {
  webServer.send_P(200, "text/html", HTML_PAGE);
}

void handleEstado() {
  String json = "{\"corriendo\":" + String(corriendo ? "true" : "false") +
                ",\"dado\":" + String(ultimoDado) +
                ",\"it\":" + String(iteracionActual) +
                ",\"iter\":" + String(config.iteraciones) +
                ",\"ms\":" + String(config.intervaloMs) +
                ",\"va\":" + String(config.velAvance) +
                ",\"vg\":" + String(config.velGiro) + "}";
  webServer.send(200, "application/json", json);
}

void handleToggle() {
  if (corriendo) {
    enviarParo();
    webServer.send(200, "text/plain", "Detenido");
  } else {
    iniciarCiclo();
    webServer.send(200, "text/plain", "Iniciado");
  }
}

void handleConfig() {
  bool cambio = false;

  if (webServer.hasArg("iter")) {
    long v = webServer.arg("iter").toInt();
    config.iteraciones = constrain(v, 1, 10000);
    cambio = true;
  }
  if (webServer.hasArg("ms")) {
    long v = webServer.arg("ms").toInt();
    config.intervaloMs = constrain(v, (long)INTERVALO_MIN, (long)INTERVALO_MAX);
    cambio = true;
  }
  if (webServer.hasArg("va")) {
    long v = webServer.arg("va").toInt();
    config.velAvance = (uint8_t)constrain(v, 0, 255);
    Serial.print("A");
    Serial.println(config.velAvance); // Actualiza al momento en el Arduino
    cambio = true;
  }
  if (webServer.hasArg("vg")) {
    long v = webServer.arg("vg").toInt();
    config.velGiro = (uint8_t)constrain(v, 0, 255);
    Serial.print("G");
    Serial.println(config.velGiro); // Actualiza al momento en el Arduino
    cambio = true;
  }

  if (cambio) {
    guardarEEPROM();
    webServer.send(200, "text/plain", "Configuracion aplicada");
  } else {
    webServer.send(400, "text/plain", "Sin parametros validos");
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH); // LED apagado al iniciar

  cargarConfig();
  randomSeed(ESP.getCycleCount());

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);

  webServer.on("/", HTTP_GET, handleRoot);
  webServer.on("/estado", HTTP_GET, handleEstado);
  webServer.on("/toggle", HTTP_GET, handleToggle);
  webServer.on("/config", HTTP_GET, handleConfig);
  webServer.begin();

  tcpServer.begin();
  tcpServer.setNoDelay(true);
}

void loop() {
  webServer.handleClient();

  if (tcpServer.hasClient()) {
    if (tcpClient) tcpClient.stop();
    tcpClient = tcpServer.accept();
  }

  if (corriendo && (millis() - ultimoEnvio >= config.intervaloMs)) {
    ultimoEnvio = millis();

    // Si ya se completaron todas las iteraciones y pasó su tiempo de ejecución, detener
    if (iteracionActual >= config.iteraciones) {
      enviarParo();
      return;
    }

    ultimoDado = random(0, 4); // 0, 1, 2 o 3
    iteracionActual++;

    // 1. Enviar resultado del dado al Arduino por Serial
    Serial.println(ultimoDado);

    // 2. Enviar solo el resultado del dado por Wi-Fi
    if (tcpClient && tcpClient.connected()) {
      tcpClient.println(ultimoDado);
    }

    digitalWrite(PIN_LED, !digitalRead(PIN_LED));
  }
}