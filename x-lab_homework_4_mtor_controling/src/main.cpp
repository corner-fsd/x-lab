#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);
void stepmotor(int steps);
void rotateClockwise(int steps);
void rotateCounterClockwise(int steps);
void setup() {
  // put your setup code here, to run once:
  pinMode(18, OUTPUT);
  pinMode(19, OUTPUT);
  pinMode(21, OUTPUT);
  pinMode(22, OUTPUT);
  Serial.begin(115200);
  Serial.println("步进电机控制初始化完成");
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.println("步进电机顺时针旋转一整圈...");
  rotateClockwise(2048); // 2048 steps for a full revolution (assuming 1.8 degree step angle)
  delay(1000);

  Serial.println("步进电机逆时针旋转一整圈...");
  rotateCounterClockwise(2048); // 2048 steps for a full revolution (assuming 1.8 degree step angle)
  delay(1000);
}

// put function definitions here:
void stepmotor(int steps) {
  // Code to control the stepper motor
  switch (steps) {
    case 0:
      digitalWrite(18, LOW);
      digitalWrite(19, LOW);
      digitalWrite(21, HIGH);
      digitalWrite(22, HIGH);
      break;
    case 1:
      digitalWrite(18, LOW);
      digitalWrite(19, HIGH);
      digitalWrite(21, HIGH);
      digitalWrite(22, LOW);
      break;
    case 2:
      digitalWrite(18, HIGH);
      digitalWrite(19, HIGH);
      digitalWrite(21, LOW);
      digitalWrite(22, LOW);  
      break;
    case 3:
      digitalWrite(18, HIGH);
      digitalWrite(19, LOW);
      digitalWrite(21, LOW);
      digitalWrite(22, HIGH);
      break;
  }
}
void rotateClockwise(int steps) {
  for (int i = 0; i < steps; i++) {
    stepmotor(i % 4);
    delay(10); 
  }
}
void rotateCounterClockwise(int steps) {
  for (int i = 0; i < steps; i++) {
    stepmotor((3 - (i % 4)) % 4);
    delay(10); 
  }
}