#include <Arduino.h>

const int SW_PIN = 5;  // D1
const int LED_PIN = 4; // D2

// ตัวแปรสำหรับเก็บสถานะ
bool ledState = false;       // เก็บสถานะไฟปัจจุบัน (false = ดับ, true = ติด)
int lastButtonState = HIGH;  // เก็บค่าปุ่มรอบที่แล้ว (เพื่อเทียบหาจังหวะกด)

void setup() {
  Serial.begin(115200);
  pinMode(SW_PIN, INPUT_PULLUP); // ใช้ตัวต้านทานภายใน (ปกติเป็น HIGH, กดเป็น LOW)
  pinMode(LED_PIN, OUTPUT);
  
  // กำหนดค่าเริ่มต้นให้ LED ดับ
  digitalWrite(LED_PIN, LOW); 
  Serial.println("--- Toggle System Ready ---");
}

void loop() {
  // 1. อ่านค่าปุ่มปัจจุบัน
  int currentButtonState = digitalRead(SW_PIN);

  // 2. เช็คจังหวะการกด (State Change Detection)
  // เงื่อนไข: ค่าปุ่มเปลี่ยนไปจากรอบที่แล้ว AND ค่าปัจจุบันคือ LOW (กดลง)
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    
    // สลับสถานะไฟ (Invert logic)
    ledState = !ledState; 
    
    // สั่งงาน LED
    digitalWrite(LED_PIN, ledState);

    // แสดงผล
    if (ledState) {
      Serial.println("Action: TOGGLE -> Light ON");
    } else {
      Serial.println("Action: TOGGLE -> Light OFF");
    }
    
    // หน่วงเวลาเล็กน้อยเพื่อกันปุ่มเบิ้ล (Debounce)
    delay(200); 
  }

  // 3. บันทึกค่าปุ่มปัจจุบันไว้ใช้เทียบในรอบถัดไป
  lastButtonState = currentButtonState;
}