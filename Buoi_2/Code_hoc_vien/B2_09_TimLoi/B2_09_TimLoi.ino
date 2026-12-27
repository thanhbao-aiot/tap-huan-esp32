// Tìm và sửa 3 lỗi để: nhấn nút 1 thì LED đỏ nháy 3 lần

int nut1 = 26;
int ledDo = 19;

void setup() {
  serial.begin(115200);
  pinMode(nut1, INPUT_PULLUP);
  pinMode(ledDo, OUTPUT);
}

void loop() {
  if (digitalRead(nut1) = LOW) {
    Serial.println("Da nhan nut");
    for (int i = 0; i > 3; i++) {
      digitalWrite(ledDo, HIGH);
      delay(200);
      digitalWrite(ledDo, LOW);
      delay(200);
    }
  }
}
