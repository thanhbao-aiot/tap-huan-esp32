// Nháy LED, dùng biến để dễ chỉnh sửa

int led = 2;
int thoiGian = 500;

void setup() {
  pinMode(led, OUTPUT);
}

void loop() {
  digitalWrite(led, HIGH);
  delay(thoiGian);
  digitalWrite(led, LOW);
  delay(thoiGian);
}
