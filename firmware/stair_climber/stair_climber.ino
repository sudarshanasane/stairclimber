/*
  Stair Climber Robot - Group 17
  Bluetooth-controlled tri-lobe wheel stair climber

  Hardware : Arduino Uno + L298N dual H-bridge + HC-05 Bluetooth module
             2 x geared DC motors (one per tri-lobe wheel)
  Control  : Any "Arduino Bluetooth RC Car" phone app that sends single
             characters:  F = forward, B = backward, L = left, R = right,
             S = stop, 0-9 / q = speed (0 = slowest, q = full speed)

  NOTE: This is the reference sketch published with the documentation.
        If the pin numbers on your robot are different, change only the
        #define lines below. Replace this file with the exact code that
        is flashed on the robot if it differs.

  HC-05 wiring (SoftwareSerial):
     HC-05 TXD -> Arduino pin 2 (BT_RX)
     HC-05 RXD -> Arduino pin 3 (BT_TX) through a 1k/2k voltage divider
     HC-05 VCC -> 5V, GND -> GND
*/

#include <SoftwareSerial.h>

// ---------- Pin map (edit to match your wiring) ----------
#define BT_RX 2    // Arduino receives on this pin (connect to HC-05 TXD)
#define BT_TX 3    // Arduino transmits on this pin (connect to HC-05 RXD)

#define ENA   9    // L298N ENA (PWM) - left motor speed
#define IN1   8    // L298N IN1 - left motor direction
#define IN2   7    // L298N IN2 - left motor direction
#define IN3   12   // L298N IN3 - right motor direction
#define IN4   11   // L298N IN4 - right motor direction
#define ENB   10   // L298N ENB (PWM) - right motor speed

// ---------- Behaviour settings ----------
const unsigned long COMMAND_TIMEOUT_MS = 1000;  // stop if no command for 1 s (safety)
const int TURN_SPEED_FACTOR_PERCENT = 70;       // turning speed as % of drive speed

SoftwareSerial bluetooth(BT_RX, BT_TX);

int driveSpeed = 200;                 // PWM 0-255. Climbing needs high torque, so start high.
unsigned long lastCommandTime = 0;

void setLeftMotor(int speedValue) {
  // speedValue: -255 (full reverse) ... 0 (stop) ... +255 (full forward)
  digitalWrite(IN1, speedValue > 0 ? HIGH : LOW);
  digitalWrite(IN2, speedValue < 0 ? HIGH : LOW);
  analogWrite(ENA, abs(speedValue));
}

void setRightMotor(int speedValue) {
  digitalWrite(IN3, speedValue > 0 ? HIGH : LOW);
  digitalWrite(IN4, speedValue < 0 ? HIGH : LOW);
  analogWrite(ENB, abs(speedValue));
}

void driveForward() {
  setLeftMotor(driveSpeed);
  setRightMotor(driveSpeed);
}

void driveBackward() {
  setLeftMotor(-driveSpeed);
  setRightMotor(-driveSpeed);
}

void turnLeft() {
  int turnSpeed = driveSpeed * TURN_SPEED_FACTOR_PERCENT / 100;
  setLeftMotor(-turnSpeed);
  setRightMotor(turnSpeed);
}

void turnRight() {
  int turnSpeed = driveSpeed * TURN_SPEED_FACTOR_PERCENT / 100;
  setLeftMotor(turnSpeed);
  setRightMotor(-turnSpeed);
}

void stopMotors() {
  setLeftMotor(0);
  setRightMotor(0);
}

void handleCommand(char command) {
  switch (command) {
    case 'F': driveForward();  break;
    case 'B': driveBackward(); break;
    case 'L': turnLeft();      break;
    case 'R': turnRight();     break;
    case 'S': stopMotors();    break;
    case 'q': driveSpeed = 255; break;
    default:
      if (command >= '0' && command <= '9') {
        // map 0-9 to PWM 100-235 (below ~100 the geared motors stall on a step)
        driveSpeed = map(command - '0', 0, 9, 100, 235);
      }
      break;
  }
}

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);
  stopMotors();

  Serial.begin(9600);      // USB serial monitor (debug)
  bluetooth.begin(9600);   // HC-05 default baud rate
  Serial.println("Stair Climber ready - waiting for Bluetooth commands");
}

void loop() {
  if (bluetooth.available()) {
    char command = bluetooth.read();
    lastCommandTime = millis();
    Serial.print("Command: ");
    Serial.println(command);
    handleCommand(command);
  }

  // Fail-safe: stop the robot if the phone disconnects or stops sending.
  if (millis() - lastCommandTime > COMMAND_TIMEOUT_MS) {
    stopMotors();
  }
}
