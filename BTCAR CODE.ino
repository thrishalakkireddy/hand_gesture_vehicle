#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// Motor Pins
#define IN1 27
#define IN2 26
#define IN3 25
#define IN4 33
#define ENA 14
#define ENB 12

// Speed values
#define NORMAL_SPEED 200
#define TURN_SPEED   120

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_CAR");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // PWM Setup for ESP32
  ledcSetup(0, 1000, 8);   // Channel 0, 1kHz, 8-bit
  ledcSetup(1, 1000, 8);   // Channel 1, 1kHz, 8-bit

  ledcAttachPin(ENA, 0);
  ledcAttachPin(ENB, 1);

  ledcWrite(0, NORMAL_SPEED);
  ledcWrite(1, NORMAL_SPEED);

  Serial.println("Car Ready - Waiting for Pitch & Roll...");
}

void forward() {
  ledcWrite(0, NORMAL_SPEED);
  ledcWrite(1, NORMAL_SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  ledcWrite(0, NORMAL_SPEED);
  ledcWrite(1, NORMAL_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void right() {
  ledcWrite(0, TURN_SPEED);
  ledcWrite(1, TURN_SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void left() {
  ledcWrite(0, TURN_SPEED);
  ledcWrite(1, TURN_SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void stopCar() {
  ledcWrite(0, 0);
  ledcWrite(1, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void loop() {

  if (SerialBT.available()) {

    String data = SerialBT.readStringUntil('\n');
    data.trim();

    int commaIndex = data.indexOf(',');

    if (commaIndex > 0) {

      float pitch = data.substring(0, commaIndex).toFloat();
      float roll  = data.substring(commaIndex + 1).toFloat();

      Serial.print("Pitch: ");
      Serial.print(pitch);
      Serial.print(" | Roll: ");
      Serial.println(roll);

      if (pitch > 15) {
        forward();
        Serial.println("FORWARD");
      }
      else if (pitch < -15) {
        backward();
        Serial.println("BACKWARD");
      }
      else if (roll > 15) {
        right();
        Serial.println("RIGHT");
      }
      else if (roll < -15) {
        left();
        Serial.println("LEFT");
      }
      else {
        stopCar();
        Serial.println("STOP");
      }
    }
  }
}
