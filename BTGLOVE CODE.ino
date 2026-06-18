#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);


uint8_t address[] = {0x94, 0x54, 0xC5, 0x6F, 0xA7, 0x16};

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Initialize ADXL345
  if (!accel.begin()) {
    Serial.println("ADXL345 not detected!");
    while (1);
  }

  Serial.println("ADXL345 Ready");

  // Start Bluetooth in MASTER mode
  SerialBT.begin("ESP32_MASTER", true);
  Serial.println("Trying to connect...");

  if (SerialBT.connect(address)) {
    Serial.println("Connected Successfully!");
  } else {
    Serial.println("Connection Failed!");
  }
}

void loop() {

  if (SerialBT.connected()) {

    sensors_event_t event;
    accel.getEvent(&event);

    float ax = event.acceleration.x;
    float ay = event.acceleration.y;
    float az = event.acceleration.z;

    // Calculate Pitch & Roll
    float pitch = atan2(ax, sqrt(ay * ay + az * az)) * 180 / PI;
    float roll  = atan2(ay, sqrt(ax * ax + az * az)) * 180 / PI;

    // Debug on Serial Monitor
    Serial.print("Pitch: ");
    Serial.print(pitch);
    Serial.print("  Roll: ");
    Serial.println(roll);

    // Send to Slave
    SerialBT.print(pitch);
    SerialBT.print(",");
    SerialBT.println(roll);

  } else {
    Serial.println("Not Connected - Retrying...");
    SerialBT.connect(address);
  }

  delay(200);
}