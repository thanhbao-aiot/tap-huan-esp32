// Đáp án bài về nhà: đèn xe ưu tiên
// Đỏ nháy nhanh 2 lần, rồi xanh nháy nhanh 2 lần

int ledDo = 19;     // D12
int ledXanh = 18;   // D13
int nhanh = 100;

void setup() {
  pinMode(ledDo, OUTPUT);
  pinMode(ledXanh, OUTPUT);
}

void loop() {
  digitalWrite(ledDo, HIGH);
  delay(nhanh);
  digitalWrite(ledDo, LOW);
  delay(nhanh);
  digitalWrite(ledDo, HIGH);
  delay(nhanh);
  digitalWrite(ledDo, LOW);
  delay(nhanh);

  digitalWrite(ledXanh, HIGH);
  delay(nhanh);
  digitalWrite(ledXanh, LOW);
  delay(nhanh);
  digitalWrite(ledXanh, HIGH);
  delay(nhanh);
  digitalWrite(ledXanh, LOW);
  delay(nhanh);
}
