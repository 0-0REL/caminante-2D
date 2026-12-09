# `src/main.cpp`

Este archivo permite que el Arduino controle el movimiento del caminante según
los comandos que recibe.

## Funciones

- `motParo()`: detiene los cuatro motores.
- `motAvanza()`: mueve los motores hacia adelante o hacia atrás.
- `motGira()`: hace girar el caminante a la derecha o a la izquierda.
- `ejecutarMovimiento()`: ejecuta el movimiento indicado por su número.
- `procesarComando()`: interpreta los comandos recibidos y actualiza el
    movimiento o las velocidades.
- `setup()`: detiene los motores al iniciar y configura la comunicación
    serial (función de configuración que se ejecuta solo una vez en cada
    reinicio, es estándar de la librería Arduino).
- `loop()`: lee los comandos seriales y los procesa al recibir un salto de
    línea (función principal del código, paso estándar para el uso
    de la librería Arduino).

## Comandos

- `S`: permite iniciar los movimientos.
- `P`: detiene los motores.
- `0`: avanzar.
- `1`: girar a la derecha.
- `2`: retroceder.
- `3`: girar a la izquierda.
- `A<número>`: establece la velocidad de avance y retroceso.
- `G<número>`: establece la velocidad de giro.

Las velocidades se limitan al rango de `0` a `255`. Al iniciar, la velocidad
de avance es `50` y la de giro es `70`. Los comandos de dirección solo se
ejecutan después de recibir `S`.
