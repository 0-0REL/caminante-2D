#include <AFMotor.h>
#include <Arduino.h>

AF_DCMotor mot1(1);
AF_DCMotor mot2(2);
AF_DCMotor mot3(3);
AF_DCMotor mot4(4);

int velAvance = 50;
int velGiro = 70;
bool enMarcha = false;
int ultimaDireccion = -1;

char bufferSerial[16];
uint8_t idxBuffer = 0;

void motParo() {
  mot1.setSpeed(0);
  mot2.setSpeed(0);
  mot3.setSpeed(0);
  mot4.setSpeed(0);
  mot1.run(RELEASE);
  mot2.run(RELEASE);
  mot3.run(RELEASE);
  mot4.run(RELEASE);
}

void motAvanza(int velocidad = 0, int sentido = FORWARD) {
  mot1.run(sentido);
  mot2.run(sentido);
  mot3.run(sentido);
  mot4.run(sentido);

  mot1.setSpeed(velocidad);
  mot2.setSpeed(velocidad);
  mot3.setSpeed(velocidad);
  mot4.setSpeed(velocidad);
}

void motGira(int velocidad = 0, int sentido = 1) {
  if (sentido) { // derecha
    mot1.run(BACKWARD);
    mot4.run(BACKWARD);
    mot2.run(FORWARD);
    mot3.run(FORWARD);
  } else { // izquierda
    mot1.run(FORWARD);
    mot4.run(FORWARD);
    mot2.run(BACKWARD);
    mot3.run(BACKWARD);
  }
  mot1.setSpeed(velocidad);
  mot2.setSpeed(velocidad);
  mot3.setSpeed(velocidad);
  mot4.setSpeed(velocidad);
}

void ejecutarMovimiento(int dir) {
  switch (dir) {
  case 0: // adelante
    motAvanza(velAvance, FORWARD);
    break;
  case 1: // derecha
    motGira(velGiro, 1);
    break;
  case 2: // atras
    motAvanza(velAvance, BACKWARD);
    break;
  case 3: // izquierda
    motGira(velGiro, 0);
    break;
  }
}

void procesarComando(const char* cmd) {
  if (cmd[0] == '\0') return;

  if (cmd[0] == 'S') {
    enMarcha = true;
    ultimaDireccion = -1;
  } else if (cmd[0] == 'P') {
    enMarcha = false;
    ultimaDireccion = -1;
    motParo();
  } else if (cmd[0] == 'A') {
    velAvance = constrain(atoi(cmd + 1), 0, 255);
    if (enMarcha && (ultimaDireccion == 0 || ultimaDireccion == 2)) {
      ejecutarMovimiento(ultimaDireccion);
    }
  } else if (cmd[0] == 'G') {
    velGiro = constrain(atoi(cmd + 1), 0, 255);
    if (enMarcha && (ultimaDireccion == 1 || ultimaDireccion == 3)) {
      ejecutarMovimiento(ultimaDireccion);
    }
  } else if (cmd[0] >= '0' && cmd[0] <= '3' && cmd[1] == '\0') {
    if (enMarcha) {
      ultimaDireccion = cmd[0] - '0';
      ejecutarMovimiento(ultimaDireccion);
    }
  }
}

void setup() {
  motParo();
  delay(1000); // espera de inicio
  Serial.begin(9600);
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\r') continue;

    if (c == '\n') {
      bufferSerial[idxBuffer] = '\0';
      procesarComando(bufferSerial);
      idxBuffer = 0;
    } else if (idxBuffer < sizeof(bufferSerial) - 1) {
      bufferSerial[idxBuffer++] = c;
    }
  }
}