#include <ArduinoBLE.h>

BLEService ledService("12345678-1234-5678-1234-56789abcdef0");

BLEStringCharacteristic ledCharacteristic(
  "abcdef01-1234-5678-1234-56789abcdef0",
  BLERead | BLEWrite,
  20
);

void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN, OUTPUT);

  if (!BLE.begin()) {
    Serial.println("BLE failed to start");
    while (1);
  }

  BLE.setLocalName("NanoLED");
  BLE.setAdvertisedService(ledService);

  ledService.addCharacteristic(ledCharacteristic);
  BLE.addService(ledService);

  ledCharacteristic.writeValue("OFF");

  BLE.advertise();
  Serial.println("BLE LED Control Ready");
}

void loop() {
  BLEDevice central = BLE.central();

  if (central) {
    Serial.println("Connected");

    while (central.connected()) {
      if (ledCharacteristic.written()) {
        String value = ledCharacteristic.value();
        Serial.print("Received: ");
        Serial.println(value);

        if (value == "ON") {
          digitalWrite(LED_BUILTIN, HIGH);
        } else if (value == "OFF") {
          digitalWrite(LED_BUILTIN, LOW);
        }
      }
    }

    Serial.println("Disconnected");
  }
}
