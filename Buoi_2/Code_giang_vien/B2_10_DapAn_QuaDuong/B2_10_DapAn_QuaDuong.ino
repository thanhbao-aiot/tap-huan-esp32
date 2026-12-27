// Đáp án bài về nhà 1: đèn xin qua đường

int nut1 = 26;      // D2
int ledDo = 19;     // D12
int ledXanh = 18;   // D13
int coi = 16;       // D5

void setup() {
  pinMode(nut1, INPUT_PULLUP);
  pinMode(ledDo, OUTPUT);
  pinMode(ledXanh, OUTPUT);
  pinMode(coi, OUTPUT);
}

void loop() {
  if (digitalRead(nut1) == LOW) {
    // Đèn đỏ, còi kêu 5 tiếng cho người đi bộ
    digitalWrite(ledXanh, LOW);
    digitalWrite(ledDo, HIGH);
    for (int i = 0; i < 5; i++) {
      tone(coi, 1000);
      delay(200);
      noTone(coi);
      delay(800);
    }
  } else {
    // Bình thường: đèn xanh cho xe đi
    digitalWrite(ledDo, LOW);
    digitalWrite(ledXanh, HIGH);
  }
}
