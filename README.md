# Comunicación BLE UART con ESP32-S3

![ESP32-S3](https://img.shields.io/badge/ESP32-S3-blue)
![Bluetooth LE](https://img.shields.io/badge/Bluetooth-LE-brightgreen)
![Arduino](https://img.shields.io/badge/Arduino-Compatible-green)

Este proyecto implementa un servicio BLE (Bluetooth Low Energy) que emula una conexión UART serial inalámbrica entre un ESP32-S3 y dispositivos móviles.

## 📋 Descripción

El ESP32-S3 actúa como servidor BLE con un servicio UART personalizado, creando dos características: RX (recibir) y TX (transmitir), permitiendo comunicación bidireccional inalámbrica.

## 🚀 Características

- Comunicación bidireccional BLE
- Notificaciones para transmisión eficiente
- Reconexión automática
- Monitor serial para depuración
- UUIDs basados en perfil UART estándar

## 📁 UUIDs

| UUID | Propósito |
|------|-----------|
| `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` | Servicio UART |
| `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` | RX (recibir) |
| `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` | TX (enviar) |

## 🔧 Requisitos

### Hardware
- ESP32-S3 (o cualquier ESP32 con BLE)
- Cable USB

### Software
- PlatformIO o Arduino IDE
- Librerías BLE para ESP32
- App BLE UART en el teléfono (Serial Bluetooth Terminal, nRF Connect, LightBlue)

## 💻 Instalación Rápida

```bash
git clone https://github.com/tu-usuario/esp32-s3-ble-uart.git
Abre en PlatformIO/Arduino IDE

Conecta tu ESP32

Compila y sube el código

📊 Uso Básico
1. Iniciar ESP32
text
Monitor serial (115200 baudios):
Iniciando ESP32-S3 BLE...
Esperando conexión BLE...
Nombre: ESP32-S3-BLE
2. Conectar desde teléfono
Busca "ESP32-S3-BLE" en app BLE

Conecta al dispositivo

3. Comunicación
Teléfono → ESP32: Escribe en la app, se muestra en monitor serial

ESP32 → Teléfono: Escribe en monitor serial, se envía a la app

📝 Ejemplo de Salida
text
Iniciando ESP32-S3 BLE...
Dispositivo conectado!
Recibido: Hola ESP32
Hola teléfono!  <- Escrito en serial
Datos enviados: Hola teléfono!
Dispositivo desconectado. Esperando conexiones...
