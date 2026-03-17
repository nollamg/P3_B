#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include <Arduino.h>

// Definir UUIDs para el servicio y características
#define SERVICE_UUID           "6E400001-B5A3-F393-E0A9-E50E24DCCA9E" // UUID del servicio UART
#define CHARACTERISTIC_UUID_RX "6E400002-B5A3-F393-E0A9-E50E24DCCA9E" // UUID para recibir datos (RX)
#define CHARACTERISTIC_UUID_TX "6E400003-B5A3-F393-E0A9-E50E24DCCA9E" // UUID para transmitir datos (TX)

// Variables globales
BLECharacteristic *pCharacteristicTX;
BLECharacteristic *pCharacteristicRX;
bool deviceConnected = false;
String receivedData = "";

// Callback para manejar conexiones y desconexiones
class MyServerCallbacks: public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) {
    deviceConnected = true;
    Serial.println("Dispositivo conectado!");
  };

  void onDisconnect(BLEServer* pServer) {
    deviceConnected = false;
    Serial.println("Dispositivo desconectado. Esperando conexiones...");
    // Reiniciar advertising para permitir nuevas conexiones
    pServer->getAdvertising()->start();
  }
};

// Callback para manejar datos recibidos
class MyCallbacks: public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    std::string rxValue = pCharacteristic->getValue();
    
    if (rxValue.length() > 0) {
      Serial.print("Recibido: ");
      for (int i = 0; i < rxValue.length(); i++) {
        Serial.print(rxValue[i]);
      }
      Serial.println();
    }
  }
};

void setup() {
  // Inicializar comunicación serial con el PC
  Serial.begin(115200);
  Serial.println("Iniciando ESP32-S3 BLE...");

  // Inicializar dispositivo BLE
  BLEDevice::init("ESP32-S3-BLE"); // Nombre del dispositivo BLE
  
  // Crear el servidor BLE
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());

  // Crear el servicio UART
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Crear característica para TX (enviar datos al teléfono)
  pCharacteristicTX = pService->createCharacteristic(
    CHARACTERISTIC_UUID_TX,
    BLECharacteristic::PROPERTY_NOTIFY
  );
  pCharacteristicTX->addDescriptor(new BLE2902());

  // Crear característica para RX (recibir datos del teléfono)
  pCharacteristicRX = pService->createCharacteristic(
    CHARACTERISTIC_UUID_RX,
    BLECharacteristic::PROPERTY_WRITE
  );
  pCharacteristicRX->setCallbacks(new MyCallbacks());

  // Iniciar el servicio
  pService->start();

  // Configurar advertising
  BLEAdvertising *pAdvertising = pServer->getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);  // funciones que ayudan con conexiones iPhone
  pAdvertising->setMinPreferred(0x12);
  
  // Iniciar advertising
  BLEDevice::startAdvertising();
  Serial.println("Esperando conexión BLE...");
  Serial.println("Nombre: ESP32-S3-BLE");
  Serial.println("UUID Servicio: " + String(SERVICE_UUID));
}

void loop() {
  // Enviar datos desde el monitor serie al teléfono vía BLE
  if (Serial.available()) {
    String data = Serial.readString();
    if (deviceConnected) {
      // Enviar los datos como notificación
      pCharacteristicTX->setValue(data.c_str());
      pCharacteristicTX->notify();
      Serial.println("Datos enviados: " + data);
    } else {
      Serial.println("No hay dispositivo conectado");
    }
  }
  
  delay(20);
}