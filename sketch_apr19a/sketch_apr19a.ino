#include <ESP32Servo.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

#define SERVICE_UUID        "12345678-1234-1234-1234-123456789012"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-210987654321"

Servo myServo;
BLEServer* pServer = NULL;
BLECharacteristic* pCharacteristic = NULL;

class MyCallbacks: public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pCharacteristic) {
    String value = pCharacteristic->getValue();
    if (value.length() > 0) {
      int bearing = value.toInt();  // the page sends text, e.g. "320"
      // Servo 90 = needle at 12 o'clock = north. Higher servo angles turn left.
      // The SG90 covers west-north-east only; southern bearings stop at an end.
      int fromNorth = (bearing + 180) % 360 - 180;  // 320 becomes -40
      int angle = constrain(90 - fromNorth, 0, 180);
      myServo.write(angle);
      Serial.printf("Bearing %d -> servo %d\n", bearing, angle);
    }
  }
};

void setup() {
  Serial.begin(115200);
  myServo.attach(13);
  myServo.write(90);  // start on N

  BLEDevice::init("HomeCompass");
  pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);
  pCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_WRITE
  );
  pCharacteristic->addDescriptor(new BLE2902());
  pCharacteristic->setCallbacks(new MyCallbacks());
  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->start();
}

void loop() {
}