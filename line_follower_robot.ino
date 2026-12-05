#include <Arduino.h>
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// Motor Pins
const int IN1 = 5;
const int IN2 = 18;
const int IN3 = 19;
const int IN4 = 21;

// IR Sensor Pins (update to your tested pins)
const int leftIR  = 12;
const int rightIR = 13;

// Mode tracking
char currentMode = 's';  // default: stopped

// ---------------- MOTOR FUNCTIONS ----------------

void forward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void backward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void spin() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ---------------- LINE FOLLOWER ----------------
// From your test: note what HIGH/LOW means on your surface
// Update these conditions to match your sensor readings

void lineFollower() {
  int L = digitalRead(leftIR);
  int R = digitalRead(rightIR);

  Serial.printf("LF | Left: %d  Right: %d\n", L, R);

  if (L == HIGH && R == HIGH) {
    forward();                    // both on line
  }
  else if (L == LOW && R == HIGH) {
    turnLeft();                   // line on right, steer left
  }
  else if (L == HIGH && R == LOW) {
    turnRight();                  // line on left, steer right
  }
  else {
    stopMotors();                 // lost line
  }
}

// ---------------- EDGE DETECTION ----------------

void edgeDetection() {
  int L = digitalRead(leftIR);
  int R = digitalRead(rightIR);

  Serial.printf("ED | Left: %d  Right: %d\n", L, R);

  if (L == LOW && R == LOW) {
    forward();                    // safe surface
  }
  else {
    backward();
    delay(500);
    spin();
    delay(400);
    stopMotors();
  }
}

// ---------------- SETUP ----------------

void setup() {
  Serial.begin(115200);           // fixed: matched baud rate
  SerialBT.begin("ESP32_Robot");

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(leftIR, INPUT);
  pinMode(rightIR, INPUT);

  stopMotors();
  Serial.println("Bluetooth Robot Ready");
  Serial.println("1=Line Follow  2=Edge Detect  f/b/l/r/s=Manual");
}

// ---------------- LOOP ----------------

void loop() {

  // Check for new BT command
  if (SerialBT.available()) {
    char cmd = SerialBT.read();

    // Only update mode for valid commands
    if (cmd == '1' || cmd == '2' ||
        cmd == 'f' || cmd == 'b' ||
        cmd == 'l' || cmd == 'r' || cmd == 's') {

      currentMode = cmd;
      Serial.printf("Mode: %c\n", currentMode);

      // Execute one-shot manual commands immediately
      switch (currentMode) {
        case 'f': forward();     break;
        case 'b': backward();    break;
        case 'l': turnLeft();    break;
        case 'r': turnRight();   break;
        case 's': stopMotors();  break;
      }
    }
  }

  // Continuously run autonomous modes every loop iteration
  switch (currentMode) {
    case '1': lineFollower();   break;
    case '2': edgeDetection();  break;
    // manual modes hold their last motor state — no action needed here
  }

  delay(10);
}
