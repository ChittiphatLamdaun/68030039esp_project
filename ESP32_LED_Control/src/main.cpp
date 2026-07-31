#include <Arduino.h>

// กำหนดขา GPIO สำหรับ LED ทั้ง 8 ดวง (สามารถเปลี่ยนตัวเลขขาได้ตามที่คุณต่อสายจริง)
const int ledPins[8] = {15, 2, 4, 16, 17, 5, 18, 19}; 

// กำหนดขา GPIO สำหรับสวิตช์ (ต่อแบบ Active LOW คือเวลากดจะเป็น LOW)
const int btnStart = 25; // สวิตช์ + (ให้ไฟเริ่มเคลื่อนที่)
const int btnStop = 26;  // สวิตช์ - (หยุดการเคลื่อนที่)

bool isMoving = false; // สถานะการเคลื่อนที่ (เริ่มต้นให้หยุดอยู่กับที่)
int currentLed = 0;    // ตำแหน่ง LED ปัจจุบัน (Index 0-7)
int direction = 1;     // ทิศทาง 1 = วิ่งไปข้างหน้า, -1 = วิ่งกลับหลัง

unsigned long previousMillis = 0;
const long interval = 100; // ความเร็วในการวิ่ง (มิลลิวินาที) ค่าน้อย = วิ่งเร็ว

void setup() {
  // ตั้งค่าขา LED เป็น OUTPUT และปิดไฟทุกดวงในตอนเริ่มต้น
  for(int i = 0; i < 8; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }
  
  // ตั้งค่าขาสวิตช์เป็น INPUT_PULLUP (เปิดใช้ตัวต้านทานภายในบอร์ด ไม่ต้องต่อตัวต้านทานภายนอก)
  pinMode(btnStart, INPUT_PULLUP);
  pinMode(btnStop, INPUT_PULLUP);
}

void loop() {
  // 1. อ่านสถานะการกดสวิตช์ตลอดเวลา
  if (digitalRead(btnStart) == LOW) {
    isMoving = true;
  }
  if (digitalRead(btnStop) == LOW) {
    isMoving = false;
  }

  // 2. ควบคุมไฟ LED ให้เคลื่อนที่ (ทำต่อเมื่อ isMoving เป็น true)
  unsigned long currentMillis = millis();
  
  if (isMoving) {
    // เช็คว่าถึงเวลาที่ต้องขยับดวงถัดไปหรือยัง (หลีกเลี่ยงการใช้ delay)
    if (currentMillis - previousMillis >= interval) {
      previousMillis = currentMillis;

      // สั่งปิด LED ทุกดวงก่อน
      for(int i = 0; i < 8; i++) {
        digitalWrite(ledPins[i], LOW);
      }

      // สั่งเปิดเฉพาะ LED ดวงปัจจุบัน
      digitalWrite(ledPins[currentLed], HIGH);

      // คำนวณตำแหน่ง LED สำหรับรอบถัดไป
      currentLed += direction;

      // ตรวจสอบเพื่อเด้งกลับทิศทางเมื่อวิ่งไปสุดขอบซ้ายหรือขวา
      if (currentLed >= 7) {
        direction = -1; // สุดขอบขวา ให้กลับทิศเป็นวิ่งกลับ
      } else if (currentLed <= 0) {
        direction = 1;  // สุดขอบซ้าย ให้กลับทิศเป็นวิ่งไป
      }
    }
  }
}