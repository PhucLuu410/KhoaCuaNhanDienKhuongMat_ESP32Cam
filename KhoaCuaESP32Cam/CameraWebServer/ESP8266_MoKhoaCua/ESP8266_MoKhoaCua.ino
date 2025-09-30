#define BLYNK_PRINT Serial


#define BLYNK_TEMPLATE_ID "TMPL6MDAlSrjd"
#define BLYNK_TEMPLATE_NAME "ESP32"
#define BLYNK_AUTH_TOKEN "WI1GEII3N1309C8ihXdX0B3-L8SyXzZg"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define CHUONG 5
#define CUA    15

LiquidCrystal_I2C lcd(0x27, 20, 4);

int canhbao = 0;
String data;
unsigned long previousMillis = 0; // Thời gian trước đó
const long interval = 3000; // Khoảng thời gian 3 giây
char ssid[] = "Hoang Phuc";
char pass[] = "0906382269";


void setup() {
  Serial.begin(115200);
  pinMode(CHUONG, OUTPUT);
  pinMode(CUA, OUTPUT);
  lcd.init();
  Wire.begin(21, 22);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DO AN CHUYEN NGANH"); 
  delay(1000); // delay here is acceptable as startup messa
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("HE THONG KHOA CUA");
  lcd.setCursor(0, 1);
  lcd.print("NHAN DIEN KHUONG MAT");
  lcd.setCursor(0, 2);
  lcd.print("Chuong Tat");
  lcd.setCursor(0, 3);
  lcd.print("Cua Dong"); 
}

void loop() {
  Blynk.run(); // Chạy Blynk để duy trì kết nối

  unsigned long currentMillis = millis(); // Lấy thời gian hiện tại
  if (currentMillis - previousMillis >= interval) { // Kiểm tra xem có vượt quá 3 giây không
    previousMillis = currentMillis; // Cập nhật thời gian trước đó

    // Kiểm tra nếu có dữ liệu từ Serial
    if (Serial.available() > 0) {
      data = Serial.readStringUntil('\n'); // Đọc chuỗi đến khi gặp dấu xuống dòng
      Serial.println(data[0]);

      if (data[0] == 'A') {
        digitalWrite(CUA, HIGH);
        lcd.setCursor(0, 3);
        lcd.print("Cua Mo    ");
        delay(2000); // Giữ trong 2 giây

        digitalWrite(CHUONG, LOW); 
        digitalWrite(CUA, LOW);
        lcd.setCursor(0, 2);
        lcd.print("Chuong Tat ");
        lcd.setCursor(0, 3);
        lcd.print("Cua Dong  ");
        delay(2000); // Giữ trong 2 giây
      }

      if (data[0] == 'B') {
        Serial.println(canhbao);
        canhbao = (canhbao + 1) % 4;
        delay(2000); // Giữ trong 2 giây
      }
      if (canhbao == 3) {
        digitalWrite(CHUONG, HIGH);
        lcd.setCursor(0, 2);
        lcd.print("Chuong Mo  ");
        lcd.setCursor(0, 3);
        lcd.print("Cua Dong  ");
      }
    }
  }
}

BLYNK_WRITE(V1) {
  int value = param.asInt();  // Get value from the app (0 or 1)
  Serial.println(value);
  if (value == 1) {  // If the button is pressed (value == 1), open the door
    digitalWrite(CUA, HIGH); 
    lcd.setCursor(0, 3);
    lcd.print("Cua Mo    "); // Display 'Cua Mo' (door open) on the LCD
  } else {  // If the button is released (value == 0), close the door
    digitalWrite(CUA, LOW);
    lcd.setCursor(0, 3);
    lcd.print("Cua Dong  "); // Display 'Cua Dong' (door closed) on the LCD
  }
}