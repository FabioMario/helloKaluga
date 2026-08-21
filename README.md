# App 1 - Hello Kaluga

En esta primera tarea de Sistemas Embebidos trabajamos con la placa **ESP32-S2-Kaluga-1** y ESP-IDF.

El objetivo fue probar el entorno de desarrollo, cargar un programa en la placa y controlar el LED RGB que viene integrado.

## Hello World

Primero probé el ejemplo `hello_world` para verificar que la placa estuviera bien conectada y que pudiera compilar, flashear y ver la salida por el monitor serie.

El programa muestra `Hello world!`, información del ESP32-S2 y después hace una cuenta regresiva antes de reiniciarse.

## Hello Kaluga

Después utilicé el proyecto `hello_kaluga`.

El LED RGB de la placa está conectado al **GPIO45** y para que funcione hay que tener colocado el **jumper RGB**.

El programa va cambiando entre los siguientes estados:

```text
Rojo → Verde → Azul → Amarillo → Apagado
```

Cada color se mantiene durante **500 ms** y después pasa al siguiente.

Al mismo tiempo, por el monitor serie se muestra el contador, el color actual y sus valores RGB.

Por ejemplo:

```text
[0] LED -> ROJO     (R= 32 G=  0 B=  0)
[1] LED -> VERDE    (R=  0 G= 32 B=  0)
[2] LED -> AZUL     (R=  0 G=  0 B= 32)
```

## Compilar y cargar

El target utilizado es:

```bash
idf.py set-target esp32s2
```

Para compilar:

```bash
idf.py build
```

Con la placa conectada al puerto UART, se puede flashear y abrir el monitor con:

```bash
idf.py -p PUERTO flash monitor
```

También se puede hacer desde los botones de la extensión ESP-IDF de Visual Studio Code.

## Resultado

Los dos proyectos compilaron y se pudieron cargar correctamente en la placa.

Con `hello_world` pude comprobar que el entorno y el monitor serie funcionaban correctamente.

Con `hello_kaluga` el LED fue cambiando de color cada medio segundo y el monitor serie mostró el estado del LED en cada cambio.

Con esto se cumplieron los requisitos principales de la App 1.
