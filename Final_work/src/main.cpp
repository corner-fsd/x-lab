#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH      128   // OLED display width, in pixels
#define SCREEN_HEIGHT     64    // OLED display height, in pixels
#define OLED_RESET        -1    // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS    0x3C  ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

// 构造对象 连接到I2C(SDA、SCL引脚)的SSD1306声明
Adafruit_SSD1306 OLED(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);




// put function declarations here:
void stepmotor(int steps);
void rotateClockwise(int steps);
void rotateCounterClockwise(int steps);
void OLED_Display_setting_hour();
void OLED_Display_setting_minute();
void OLED_Display_setting_switch();
void OLED_Display_setting_add();
void OLED_Display_setting_subtract();
void OLED_Display_count();
void OLED_Display_count_start();
int setting = 0; // 0 for hour, 1 for minute
int hour = 0;
int minute = 0;


void setup() {
  // put your setup code here, to run once:
  pinMode(13, OUTPUT); //motor pin 1
  pinMode(12, OUTPUT); //motor pin 2
  pinMode(14, OUTPUT); //motor pin 3
  pinMode(27, OUTPUT); //motor pin 4

  pinMode(36, INPUT); // sw4
  pinMode(39, INPUT); // sw3
  pinMode(34, INPUT); // sw2
  pinMode(35, INPUT); // sw1
  
  pinMode(22, OUTPUT); //oled SCL
  pinMode(23, OUTPUT); //oled SD

  Wire.setPins(23, 22); // 先设置引脚：SDA=23, SCL=22
  Wire.begin();         // 然后初始化

  // 初始化OLED
  if(!OLED.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // 失败则停机
  }
  
  // 显示初始画面
  OLED.clearDisplay();
  OLED.setTextSize(2);
  OLED.setTextColor(SSD1306_WHITE);
  OLED.setCursor(0, 0);
  OLED.println("00:00");
  OLED.display();

  Serial.begin(115200);
  Serial.println("初始化完成");
}
bool last1 = HIGH, last2 = HIGH, last3 = HIGH, last4 = HIGH;
unsigned long lastTick = 0;
unsigned long now = 0;
bool countingDown = false;
void loop() {
  bool sw1 = digitalRead(35);
  bool sw2 = digitalRead(34);
  bool sw3 = digitalRead(39);
  bool sw4 = digitalRead(36);
	now = millis();
  if (sw1 == LOW && last1 == HIGH) {
    // 按键按下瞬间执行
    OLED_Display_setting_add();
    delay(50); // 简单去抖，也可用 millis 非阻塞
  }
  last1 = sw1;

  if (sw2 == LOW && last2 == HIGH) {
    OLED_Display_setting_subtract();
    delay(50);
  }
  last2 = sw2;

  if (sw3 == LOW && last3 == HIGH) {
    OLED_Display_setting_switch();
    delay(50);
  }
  last3 = sw3;

  if (sw4 == LOW && last4 == HIGH) {
    OLED_Display_count_start();
    delay(50);
  }
  last4 = sw4;
// 倒计时处理
if (countingDown) {
    unsigned long now = millis();
    if (now - lastTick >= 1000) {
        lastTick = now;
        if (minute == 0) {
            if (hour == 0) {
                countingDown = false; // 倒计时结束
                  rotateCounterClockwise(4096);
            } else {
                hour--;
                minute = 59;
				rotateCounterClockwise(205); 
            }
        } else {
            minute--;
			rotateCounterClockwise(205);
        }
        OLED_Display_count(); // 更新显示
        if (hour == 0 && minute == 0) {
            countingDown = false;
            // 结束处理
        }
    }
}
  delay(10);
}
// put function definitions here:
void stepmotor(int steps) {
  // Code to control the stepper motor
  switch (steps) {
    case 0:
      digitalWrite(13, LOW);
      digitalWrite(12, LOW);
      digitalWrite(14, HIGH);
      digitalWrite(27, HIGH);
      break;
    case 1:
      digitalWrite(13, LOW);
      digitalWrite(12, HIGH);
      digitalWrite(14, HIGH);
      digitalWrite(27, LOW);
      break;
    case 2:
      digitalWrite(13, HIGH);
      digitalWrite(12, HIGH);
      digitalWrite(14, LOW);
      digitalWrite(27, LOW);  
      break;
    case 3:
      digitalWrite(13, HIGH);
      digitalWrite(12, LOW);
      digitalWrite(14, LOW);
      digitalWrite(27, HIGH);
      break;
  }
}
void rotateClockwise(int steps) {
  for (int i = 0; i < steps; i++) {
    stepmotor(i % 4);
    delay(2.5); 
  }
}
void rotateCounterClockwise(int steps) {
  for (int i = 0; i < steps; i++) {
    stepmotor((3 - (i % 4)) % 4);
    delay(2.5); 
  }
}
void OLED_Display_setting_hour() {
	setting = 1;
  OLED.clearDisplay();
  OLED.setTextSize(2);      // Normal 1:1 pixel scale
  OLED.setTextColor(SSD1306_WHITE); // Draw white text
  OLED.setCursor(0,0);     // Start at top-left corner
  OLED.println(F(" ."));
  OLED.printf("%02d", hour);
  OLED.print(F(":"));
  OLED.printf("%02d", minute);
  OLED.display();
}
void OLED_Display_setting_minute() {
	setting = 0;
  OLED.clearDisplay();
  OLED.setTextSize(2);      // Normal 1:1 pixel scale
  OLED.setTextColor(SSD1306_WHITE); // Draw white text
  OLED.setCursor(0,0);     // Start at top-left corner
  OLED.println(F("    ."));
  OLED.printf("%02d", hour);
  OLED.print(F(":"));
  OLED.printf("%02d", minute);
  OLED.display();
}
void OLED_Display_setting_switch() {
	setting = 1 - setting; // 切换设置模式
	if (setting == 1) {
		OLED_Display_setting_hour();
	} else {
		OLED_Display_setting_minute();
	}
}
void OLED_Display_setting_add() {
	if (setting == 1) {
		hour = (hour + 1) % 24;
			OLED_Display_setting_hour();
	} else {
		minute = (minute + 1) % 60;
		OLED_Display_setting_minute();
	}

}
void OLED_Display_setting_subtract() {
	if (setting == 1) {
		hour = (hour - 1 + 24) % 24;
		OLED_Display_setting_hour();
	} else {
		minute = (minute - 1 + 60) % 60;
		OLED_Display_setting_minute();
	}
}
void OLED_Display_count() {
  OLED.clearDisplay();
  OLED.setTextSize(2);      // Normal 1:1 pixel scale
  OLED.setTextColor(SSD1306_WHITE); // Draw white text
  OLED.setCursor(0,0);     // Start at top-left corner
  OLED.printf("%02d", hour);
  OLED.print(F(":"));
  OLED.printf("%02d", minute);
  OLED.display();
}
void OLED_Display_count_start() {
    if (hour == 0 && minute == 0) return; // 不启动
    countingDown = true;
    lastTick = millis();
    OLED_Display_count(); // 显示初始值
}