// Hai LED trên shield sáng luân phiên

int ledDo = 19;     // D12
int ledXanh = 18;   // D13
int thoiGian = 500;

void setup() {
  pinMode(ledDo, OUTPUT);
  pinMode(ledXanh, OUTPUT);
}

void loop() {
  digitalWrite(ledDo, HIGH);
  digitalWrite(ledXanh, LOW);
  delay(thoiGian);

  digitalWrite(ledDo, LOW);
  digitalWrite(ledXanh, HIGH);
  delay(thoiGian);
}
