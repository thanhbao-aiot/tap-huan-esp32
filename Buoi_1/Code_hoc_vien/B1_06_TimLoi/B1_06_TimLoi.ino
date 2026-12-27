// Tìm và sửa 3 lỗi để LED đỏ và LED xanh sáng luân phiên

int ledDo = 19;
int ledXanh = 18

void setup() {
  pinMode(ledDo, OUTPUT);
}

void loop() {
  digitalWrite(ledDo, HIGH);
  digitalWrite(ledXanh, LOW);
  delay(500);

  digitalwrite(ledDo, LOW);
  digitalWrite(ledXanh, HIGH);
  delay(500);
}
