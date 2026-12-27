// Hàm có tham số: nháy LED đỏ theo số lần tự chọn

int ledDo = 19;     // D12

void nhay(int soLan) {
  for (int i = 0; i < soLan; i++) {
    digitalWrite(ledDo, HIGH);
    delay(200);
    digitalWrite(ledDo, LOW);
    delay(200);
  }
}

void setup() {
  pinMode(ledDo, OUTPUT);
}

void loop() {
  nhay(2);
  delay(1000);
  nhay(5);
  delay(1000);
}
