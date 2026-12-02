#include <AFMotor.h>
#include <Servo.h>
#include "HUSKYLENS.h"

#define SPEED 120
#define SERVO 10

Servo servo;

AF_DCMotor ldM3(1); // Prednje desno
AF_DCMotor ddM4(2); // Prednje lijevo
AF_DCMotor dgM1(3); // Zadnje lijevo
AF_DCMotor lgM2(4); // Zadnje desno

// Dvije HuskyLens kamere
HUSKYLENS huskylens1; // Serial3 (TX3 = pin 14, RX3 = pin 15)
HUSKYLENS huskylens2; // Serial2 (TX2 = pin 16, RX2 = pin 17)

void spin() {
  dgM1.run(FORWARD);
  lgM2.run(BACKWARD);
  ldM3.run(BACKWARD);
  ddM4.run(FORWARD);
}

void desno() {
  dgM1.run(BACKWARD);
  lgM2.run(FORWARD);
  ldM3.run(BACKWARD);
  ddM4.run(FORWARD);
}

void lijevo() {
  dgM1.run(FORWARD);
  lgM2.run(BACKWARD);
  ldM3.run(FORWARD);
  ddM4.run(BACKWARD);
}

void naprijed() {
  dgM1.run(FORWARD);
  lgM2.run(FORWARD);
  ldM3.run(FORWARD);
  ddM4.run(FORWARD);
}

void stani() {
  dgM1.run(RELEASE);
  lgM2.run(RELEASE);
  ldM3.run(RELEASE);
  ddM4.run(RELEASE);
}

void citajKamere() {
  // Citanje prve kamere (huskylens1 na Serial3)
 /* if (huskylens1.request()) {
    if (huskylens1.available()) {
      HUSKYLENSResult result1 = huskylens1.read();
      Serial.print(F("[HL1] X: "));
      Serial.print(result1.xCenter);
      Serial.print(F(" Y: "));
      Serial.print(result1.yCenter);
      Serial.print(F(" ID: "));
      Serial.println(result1.ID);
    }
  } else {
    Serial.println(F("Greska pri citanju huskylens1 (Serial3)!"));
  }
*/
  // Citanje druge kamere (huskylens2 na Serial2)
  if (huskylens2.request()) {
    if (huskylens2.available()) {
      HUSKYLENSResult result2 = huskylens2.read();
      Serial.print(F("[HL2] X: "));
      Serial.print(result2.xCenter);
      Serial.print(F(" Y: "));
      Serial.print(result2.yCenter);
      Serial.print(F(" ID: "));
      Serial.println(result2.ID);
    }
  } else {
    Serial.println(F("Greska pri citanju huskylens2 (Serial2)!"));
  }
}

void setup() {
  Serial.begin(9600);
  Serial2.begin(9600);
  //Serial3.begin(9600);

  // 1. Prvo povezivanje s drugom HuskyLens kamerom (huskylens2 na Serial2)
  while (!huskylens2.begin(Serial2)) {
    Serial.println(F("Greska: Nije moguce spojiti huskylens2 na Serial2!"));
    delay(500);
  }
  Serial.println(F("huskylens2 uspjesno spojen na Serial2!"));

  // 2. Zatim povezivanje s prvom HuskyLens kamerom (huskylens1 na Serial3)
 /* while (!huskylens1.begin(Serial3)) {
    Serial.println(F("Greska: Nije moguce spojiti huskylens1 na Serial3!"));
    delay(500);
  }
  Serial.println(F("huskylens1 uspjesno spojen na Serial3!"));*/

  // Postavljanje brzine motora
  dgM1.setSpeed(SPEED);
  lgM2.setSpeed(SPEED);
  ldM3.setSpeed(SPEED);
  ddM4.setSpeed(SPEED);

  stani();
}

void loop() {
  citajKamere();
  delay(50);
}