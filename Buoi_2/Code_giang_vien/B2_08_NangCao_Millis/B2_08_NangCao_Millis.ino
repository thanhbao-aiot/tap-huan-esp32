// Nâng cao: LED xanh tự nháy mà nút 1 vẫn phản hồi ngay

int nut1 = 26;      // D2
int ledDo = 19;     // D12
int ledXanh = 18;   // D13

unsigned long lanTruoc = 0;
bool dangSang = false;

void setup() {
  pinMode(nut1, INPUT_PULLUP);
  pinMode(ledDo, OUTPUT);
  pinMode(ledXanh, OUTPUT);
}

void loop() {
  // Cứ đủ 1 giây thì đổi trạng thái LED xanh
  if (millis() - lanTruoc >= 1000) {
    lanTruoc = millis();
    dangSang = !dangSang;
    digitalWrite(ledXanh, dangSang);
  }

  // Không bị delay chặn nên nút phản hồi ngay
  if (digitalRead(nut1) == LOW) {
    digitalWrite(ledDo, HIGH);
  } else {
    digitalWrite(ledDo, LOW);
  }
}
