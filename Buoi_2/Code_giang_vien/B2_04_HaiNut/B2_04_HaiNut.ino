// Nút 1 điều khiển LED đỏ, nút 2 điều khiển LED xanh

int nut1 = 26;      // D2
int nut2 = 25;      // D3
int ledDo = 19;     // D12
int ledXanh = 18;   // D13

void setup() {
  pinMode(nut1, INPUT_PULLUP);
  pinMode(nut2, INPUT_PULLUP);
  pinMode(ledDo, OUTPUT);
  pinMode(ledXanh, OUTPUT);
}

void loop() {
  if (digitalRead(nut1) == LOW) {
    digitalWrite(ledDo, HIGH);
  } else {
    digitalWrite(ledDo, LOW);
  }

  if (digitalRead(nut2) == LOW) {
    digitalWrite(ledXanh, HIGH);
  } else {
    digitalWrite(ledXanh, LOW);
  }
}
