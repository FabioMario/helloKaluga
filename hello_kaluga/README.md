| Supported Targets | ESP32-S2 |
| ----------------- | -------- |

# Hello Kaluga — App 1 (Clase 1)

Firmware base de la **App 1** de la Clase 1. Hace **parpadear/ciclar el LED
RGB direccionable** (WS2812) de la placa **ESP32-S2-Kaluga-1** y **publica el
estado por el monitor serie**. Es el primer contacto con un periférico real
de la placa.

Este proyecto implementa el ejemplo
[clase-1/ejemplos/hello_kaluga](../../clase-1/ejemplos/hello_kaluga) y toma
como referencia la configuración del proyecto que ya funciona
[projects/hello_world](../hello_world) (VS Code, ESP-IDF, clangd,
devcontainer).

## Hardware

- **LED RGB direccionable** en **GPIO45** de la Kaluga-1.
- ⚠️ **Coloca el jumper RGB** en la placa: sin él, el LED no recibe señal.
- Target ESP-IDF: **`esp32s2`**.

## Estructura

```
hello_kaluga/
├── CMakeLists.txt
├── main/
│   ├── CMakeLists.txt
│   ├── idf_component.yml      Declara la dependencia espressif/led_strip
│   └── hello_kaluga_main.c
└── README.md   (este archivo)
```

El componente `espressif/led_strip` se descarga **automáticamente** al
compilar por primera vez (queda en la carpeta `managed_components/`).

## Cómo compilar, flashear y monitorear

Con la extensión **ESP-IDF para VS Code** usa los botones de la barra
inferior, o desde la terminal de ESP-IDF:

```bash
idf.py set-target esp32s2
idf.py build
idf.py -p /dev/cu.usbserial-XXXX flash monitor
```

- Sustituye `/dev/cu.usbserial-XXXX` por tu puerto (ver `ls /dev/cu.*` en macOS).
- Conecta el cable al puerto **UART** de la placa.
- Salir del monitor: `Ctrl + ]`.

## Qué hace

1. Configura el LED RGB (GPIO45) mediante el componente `led_strip` (RMT).
2. Recorre en bucle una secuencia de colores (rojo, verde, azul, amarillo,
   apagado), cambiando cada 500 ms.
3. Imprime por el monitor serie el número de iteración y el color aplicado.

## Salida esperada

```
I (xxx) hello_kaluga: Hola desde la ESP32-S2-Kaluga-1
I (xxx) hello_kaluga: Controlando el LED RGB en GPIO45 (jumper RGB requerido)
I (xxx) hello_kaluga: [0] LED -> ROJO     (R= 32 G=  0 B=  0)
I (xxx) hello_kaluga: [1] LED -> VERDE    (R=  0 G= 32 B=  0)
I (xxx) hello_kaluga: [2] LED -> AZUL     (R=  0 G=  0 B= 32)
...
```

...y el LED de la placa cambiando de color en sincronía.

## Ideas para extender (App 1)

- Efecto de **respiración** (variar el brillo suavemente).
- Efecto **arcoíris** recorriendo el matiz (HSV).
- Cambiar velocidad/patrón según un contador.
- Imprimir *heap* libre y *uptime* junto al estado del LED.

## Solución de problemas

| Síntoma | Solución |
|---|---|
| El LED no enciende | Colocar el **jumper RGB**; verificar GPIO45 |
| No compila (`led_strip.h`) | Comprobar conexión a Internet en el primer *build* |
| `Failed to connect` al flashear | Secuencia **BOOT + RST** (modo bootloader) |
| Monitor con caracteres raros | Verificar **115200** baudios y puerto correcto |

## Referencias

- Guía de conexión e instalación:
  [../../bibliografia/Guia-Kaluga-1-macOS-ESP-IDF-VSCode.md](../../bibliografia/Guia-Kaluga-1-macOS-ESP-IDF-VSCode.md)
- Espressif, *ESP32-S2-Kaluga-1 User Guide* (LED RGB en GPIO45, jumper RGB).
- Componente `espressif/led_strip` en el ESP Component Registry.
