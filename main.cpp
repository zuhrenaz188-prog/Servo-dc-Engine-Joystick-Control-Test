#include <Servo.h>
#include <Arduino.h>

Servo servo1;
Servo servo2;

int joy1X = A0;
int joy1Y = A1;
int joy2X = A2;
int joy2Y = A3;

int ENA = 5;
int IN1 = 6;
int IN2 = 7;

int ENB = 9;
int IN3 = 10;
int IN4 = 11;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  servo1.attach(3);
  servo2.attach(4);

  Serial.begin(9600);
}

void loop() {
  int x1 = analogRead(joy1X);
  int y1 = analogRead(joy1Y);

  int x2 = analogRead(joy2X);
  int y2 = analogRead(joy2Y);

  int motorSpeed = map(y1, 0, 1023, -255, 255);

  if (motorSpeed > 20) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    analogWrite(ENA, motorSpeed);
  } 
  else if (motorSpeed < -20) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    analogWrite(ENA, -motorSpeed);
  } 
  else {
    analogWrite(ENA, 0);
  }

  int turn = map(x1, 0, 1023, -255, 255);

  if (turn > 20) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(ENB, turn);
  } 
  else if (turn < -20) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    analogWrite(ENB, -turn);
  } 
  else {
    analogWrite(ENB, 0);
  }

  int servoPos1 = map(x2, 0, 1023, 0, 180);
  int servoPos2 = map(y2, 0, 1023, 0, 180);

  servo1.write(servoPos1);
  servo2.write(servoPos2);

  delay(20);
}