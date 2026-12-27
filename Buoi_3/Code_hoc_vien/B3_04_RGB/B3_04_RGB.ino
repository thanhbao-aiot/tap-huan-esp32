// Đèn RGB lần lượt đỏ, xanh lá, xanh dương, vàng

int chanDo = 13;          // D9
int chanXanhLa = 23;      // D11
int chanXanhDuong = 5;    // D10

void setup() {
  pinMode(chanDo, OUTPUT);
  pinMode(chanXanhLa, OUTPUT);
  pinMode(chanXanhDuong, OUTPUT);
}

void loop() {
  // Đỏ
  analogWrite(chanDo, 255);
  analogWrite(chanXanhLa, 0);
  analogWrite(chanXanhDuong, 0);
  delay(1000);

  // Xanh lá
  analogWrite(chanDo, 0);
  analogWrite(chanXanhLa, 255);
  analogWrite(chanXanhDuong, 0);
  delay(1000);

  // Xanh dương
  analogWrite(chanDo, 0);
  analogWrite(chanXanhLa, 0);
  analogWrite(chanXanhDuong, 255);
  delay(1000);

  // Vàng
  analogWrite(chanDo, 255);
  analogWrite(chanXanhLa, 255);
  analogWrite(chanXanhDuong, 0);
  delay(1000);
}
