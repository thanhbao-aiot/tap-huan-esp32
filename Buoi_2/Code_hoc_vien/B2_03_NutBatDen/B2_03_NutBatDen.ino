// Giữ nút 1 thì LED đỏ sáng, thả ra thì tắt

int nut1 = 26;      // D2
int ledDo = 19;     // D12

void setup() {
  pinMode(nut1, INPUT_PULLUP);
  pinMode(ledDo, OUTPUT);
}

void loop() {
  if (digitalRead(nut1) == LOW) {
    digitalWrite(ledDo, HIGH);
  } else {
    digitalWrite(ledDo, LOW);
  }
}
