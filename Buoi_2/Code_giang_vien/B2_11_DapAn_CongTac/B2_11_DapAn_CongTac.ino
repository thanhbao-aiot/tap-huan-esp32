// Đáp án bài về nhà 3: nhấn một lần thì sáng, nhấn lần nữa thì tắt

int nut1 = 26;      // D2
int ledDo = 19;     // D12
bool dangSang = false;

void setup() {
  pinMode(nut1, INPUT_PULLUP);
  pinMode(ledDo, OUTPUT);
}

void loop() {
  if (digitalRead(nut1) == LOW) {
    dangSang = !dangSang;
    digitalWrite(ledDo, dangSang);
    delay(300);
  }
}
