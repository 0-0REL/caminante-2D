# `src/main.cpp`

Este archivo configura el ESP-01S para generar resultados aleatorios, controlar
el ciclo de movimiento y permitir su configuración desde una página web.

## Funciones

- `guardarEEPROM()`: guarda la configuración para conservarla al reiniciar.
- `cargarConfig()`: carga la configuración guardada o establece los valores
  iniciales.
- `enviarParo()`: detiene el ciclo y envía la señal de paro al Arduino y al
  cliente conectado por Wi-Fi.
- `iniciarCiclo()`: inicia un ciclo y envía al Arduino las velocidades
  configuradas.
- `handleRoot()`: muestra la página web de control.
- `handleEstado()`: entrega el estado actual y la configuración.
- `handleToggle()`: inicia o detiene el ciclo.
- `handleConfig()`: actualiza y guarda los parámetros recibidos desde la
  página.
- `setup()`: inicializa la comunicación serial, la red Wi-Fi y los servidores
  web y TCP.
- `loop()`: atiende las conexiones, genera resultados entre `0` y `3` según
  el intervalo configurado y detiene el ciclo al completar las iteraciones.
