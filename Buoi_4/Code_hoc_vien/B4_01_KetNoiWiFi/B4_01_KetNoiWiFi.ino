// Kết nối ESP32 vào WiFi, in ra địa chỉ IP

#include <WiFi.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

void setup() {
  Serial.begin(115200);
  WiFi.begin(tenWiFi, matKhau);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Da co WiFi, IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
}
