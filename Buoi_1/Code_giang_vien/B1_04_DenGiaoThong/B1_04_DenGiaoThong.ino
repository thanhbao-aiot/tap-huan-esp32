// Đèn giao thông mini: đỏ = dừng, xanh = đi

int ledDo = 19;     // D12
int ledXanh = 18;   // D13

int thoiGianDo = 5000;
int thoiGianXanh = 4000;
int thoiGianNhay = 300;

void setup() {
  pinMode(ledDo, OUTPUT);
  pinMode(ledXanh, OUTPUT);
}

void loop() {
  // Đèn đỏ
  digitalWrite(ledXanh, LOW);
  digitalWrite(ledDo, HIGH);
  delay(thoiGianDo);

  // Đèn xanh
  digitalWrite(ledDo, LOW);
  digitalWrite(ledXanh, HIGH);
  delay(thoiGianXanh);

  // Xanh nháy 2 lần, báo sắp chuyển đỏ
  digitalWrite(ledXanh, LOW);
  delay(thoiGianNhay);
  digitalWrite(ledXanh, HIGH);
  delay(thoiGianNhay);
  digitalWrite(ledXanh, LOW);
  delay(thoiGianNhay);
  digitalWrite(ledXanh, HIGH);
  delay(thoiGianNhay);
}
