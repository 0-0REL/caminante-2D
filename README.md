# Caminante 2D

Un caminante aleatorio es un modelo matemático donde la entidad se mueve sucesivamente escogiendo una dirección al azar.

Este proyecto usa un dado de cuatro resultados para elegir entre avanzar,
retroceder o girar a la derecha o a la izquierda. Un Arduino controla los
motores y un ESP-01S (pequeño módulo con conexión Wi-Fi) genera los
resultados y permite configurar las pruebas.

Los códigos de caminante/ y esp-01s-server/ fueron trabajados sobre
[PlatformIO](https://platformio.org/).

## Estructura

- [`caminante/`](caminante/): programa del Arduino para controlar
  los motores.
  Consulta su [README](caminante/README.md).
- [`esp-01s-server/`](esp-01s-server/): programa del ESP-01S, servidor web y
  envío de resultados por Wi-Fi. Consulta su
  [README](esp-01s-server/README.md).
- [`2d_walker.py`](2d_walker.py): recibe los resultados del ESP-01S y los guarda
  en `dado_resultados.txt`.

## Wiki

Consulta la [wiki del proyecto](https://github.com/0-0REL/caminante-2D/wiki) para conocer su funcionamiento, componentes y uso.

## Uso

1. Carga el programa de `caminante/` en el Arduino Uno y el de
   `esp-01s-server/` en el ESP-01S. Consulta los README de cada componente para sus requisitos y configuración (paso ya cubierto por robot realizado curso Probabilidad B26).
2. Enciende los dispositivos y conecta tu computador a la red Wi-Fi
   `ESP01S_Dado` (contraseña: `12345678`).
3. Desde el computador, ejecuta `python 2d_walker.py`. El programa espera la
   conexión con el ESP-01S y guarda los resultados recibidos en
   `dado_resultados.txt`.
4. Abre `http://192.168.4.1` en un navegador, configura las iteraciones, la
   frecuencia y las velocidades, y selecciona **Iniciar**.
        <p align="center">
            <img src="assets/img_reference_1.jpg" alt="Página del puerto" width="400">
        </p>
5. Al terminar, los resultados quedan guardados en el archivo. Puedes iniciar
   otra prueba desde la misma página.

### Video de prueba

<div align="center">
  <video controls width="350">
    <source src="assets/demo_1.mp4" type="video/mp4">
    Tu navegador no puede reproducir este video.
  </video>
</div>
