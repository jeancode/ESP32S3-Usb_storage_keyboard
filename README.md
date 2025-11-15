### ESP32-S3 — HID Keyboard + USB Mass Storage Persistente (LittleFS)

Este proyecto convierte un ESP32-S3 en un dispositivo USB dual:
✔ Teclado HID (envía comandos automáticamente al presionar un botón)
✔ Unidad de almacenamiento USB (MSC) persistente, usando un archivo disk.bin dentro de LittleFS

El ESP32 se comporta como una memoria USB real, y todo lo que escribas desde la PC se guarda en su flash.

📌 Características principales

Emulación HID Keyboard mediante USBHIDKeyboard.

Emulación de almacenamiento USB (USB MSC) con callbacks de lectura/escritura.

Imagen de disco persistente dentro de LittleFS (/disk.bin).

Botón físico en el pin 0 para disparar una secuencia automática:

Win+R

Ejecutar cmd

Abrir notepad

Escribir un mensaje

Compatible únicamente con ESP32-S3 (USB nativo).

🛠️ Requisitos
Hardware

ESP32-S3 (DevKitC, WROOM, WROVER, S3 SuperMini, etc.)

Cable USB-C de datos (no sólo carga)

Botón conectado al pin 0

Software

Arduino IDE o PlatformIO

ESP32 Arduino Core 2.0.14+ o 3.x
(Debe incluir soporte para TinyUSB, HID, MSC)
