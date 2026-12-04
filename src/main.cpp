#include <Arduino.h>
#include <Servo.h>
#include <VoiceRecognitionV3.h>
#include "SoftwareSerial.h"

#define forwardRec (0)
#define backwardRec (1)
#define rightRec (2)
#define leftRec (3)

//VR myVR(2,3);    // 2:RX 3:TX
Servo servo1;
Servo servo2;

uint8_t records[7]; // save record
uint8_t buf[64];


const int servo1Pin = 6;
const int servo2Pin = 5;

const int forwardAngle = 80;
const int centerAngle = 90;
const int backwardAngle = 100; 
const int onLen = 2000; 
const int delayLen = 500;

SoftwareSerial BT(2, 3);  //New object, receive foot 2, send foot 3
char val;  //Store received variables

void moveForward() {
  Serial.println("Forward");
  servo1.attach(servo1Pin);
  servo1.write(forwardAngle);
  delay(onLen);
  servo1.write(centerAngle);
  delay(delayLen);
  servo1.detach();
}

void moveBackward() {
  Serial.println("Back");
  servo1.attach(servo1Pin);
  servo1.write(backwardAngle);
  delay(onLen);
  servo1.write(centerAngle);
  delay(delayLen);
  servo1.detach();
}

void turnLeft() {
  Serial.println("Left");
  servo2.attach(servo2Pin);
  servo2.write(forwardAngle);
  delay(onLen);
  servo2.write(centerAngle);
  delay(delayLen);
  servo2.detach();
}

void turnRight() {
  Serial.println("Right");
  servo2.attach(servo2Pin);
  servo2.write(backwardAngle);
  delay(onLen);
  servo2.write(centerAngle);
  delay(delayLen);
  servo2.detach();
}

void printHelp() {
  Serial.println("Commands: forward, backward, right, left, stop, help");
}

void setup() {
  //myVR.begin(9600);
  Serial.begin(9600);
  BT.begin(9600);  //set baud rate 
  delay(3000); //delay 5000ms
  BT.print("AT"); //Send AT.
  delay(500);
  printHelp();
  // if(myVR.clear() == 0){  // Clear any existing active commands from module memory
  //   Serial.println("Recognizer cleared.");
  // } else {
  //   // If the module isn't connected properly, freeze execution here
  //   while(1); 
  // }
  // if(myVR.load((uint8_t)forwardRec) >= 0)  Serial.println("Forward loaded");
  // if(myVR.load((uint8_t)backwardRec) >= 0) Serial.println("Backward loaded");
  // if(myVR.load((uint8_t)rightRec) >= 0)    Serial.println("Right loaded");
  // if(myVR.load((uint8_t)leftRec) >= 0)     Serial.println("Left loaded");
}

void loop() {
  // 1. Check for Voice Commands
  //int ret = myVR.recognize(buf, 50);
  int ret = BT.read();
  // if (ret > 0) {
  //   if (buf[1] == forwardRec) {
  //     moveForward();
  //   }
  //   else if (buf[1] == backwardRec) {
  //     moveBackward();
  //   }
  //   else if (buf[1] == rightRec) {
  //     turnRight();
  //   }
  //   else if (buf[1] == leftRec) {
  //     turnLeft();
  //   }
  // }

  // 2. Check for Serial Monitor Input (Keyboard Commands)
  if (Serial.available() > 0) {
    char receivedChar = Serial.read();

    if (receivedChar == 'f') {
      moveForward();
    }
    else if (receivedChar == 'b') {
      moveBackward();
    }
    else if (receivedChar == 'r') {
      turnRight();
    }
    else if (receivedChar == 'l') {
      turnLeft();
    }
  }
}