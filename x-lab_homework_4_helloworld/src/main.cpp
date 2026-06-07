#include <Arduino.h>

// put function declarations here:
int myFunction(int, int);

void setup() {
  // put your setup code here, to run once:
  int result = myFunction(2, 3);
  pinMode(18, OUTPUT);
  pinMode(2, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(12, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(18, HIGH); // 输出高电平
  delay(1000);
  digitalWrite(18, LOW);  // 输出低电平
  delay(1000);
  digitalWrite(2, HIGH); // 输出高电平
  delay(1000);
  digitalWrite(2, LOW);  // 输出低电平
  delay(1000);
  digitalWrite(4, HIGH); // 输出高电平
  delay(1000);
  digitalWrite(4, LOW);  // 输出低电平
  delay(1000);
  digitalWrite(5, HIGH); // 输出高电平
  delay(1000);
  digitalWrite(5, LOW);  // 输出低电平
  delay(1000);
    digitalWrite(12, HIGH); // 输出高电平
  delay(1000);
  digitalWrite(12, LOW);  // 输出低电平
  delay(1000);
}

// put function definitions here:
int myFunction(int x, int y) {
  return x + y;
}