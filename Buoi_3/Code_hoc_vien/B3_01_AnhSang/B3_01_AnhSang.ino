// Đọc cảm biến ánh sáng, in ra số từ 0 đến 4095

int cambien = 4;    // A1

void setup() {
  Serial.begin(115200);
}

void loop() {
  int anhSang = analogRead(cambien);
  Serial.println(anhSang);
  delay(300);
}
