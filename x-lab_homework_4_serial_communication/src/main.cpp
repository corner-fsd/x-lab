#include <Arduino.h>

int flag_1 = 0;
int flag_2 = 0;
void setup() {
    Serial.begin(115200);  // 初始化串口，设置波特率为 115200
    pinMode(18, OUTPUT);
    pinMode(19, OUTPUT);
}

void loop() {
    if (Serial.available() > 0) {  // 检查是否有数据可读
    char input = Serial.read();
    switch (input){
        case '1':
        if (flag_1 == 0){
            flag_1 = 1;
        } else {
            flag_1 = 0;
        }
        if (flag_1 == 0){
            digitalWrite(18, LOW);
            Serial.println("LED1 已熄灭");
        } else {
        digitalWrite(18, HIGH);
        Serial.println("LED1 已点亮");  }
        break;
        case '2':
            if (flag_2 == 0){
                flag_2 = 1;
            } else {
                flag_2 = 0;
            }
        if (flag_2 == 0){
            digitalWrite(19, LOW);
            Serial.println("LED2 已熄灭");
        } else {
            digitalWrite(19, HIGH);
            Serial.println("LED2 已点亮");
        }
        break;
    }
    }
}