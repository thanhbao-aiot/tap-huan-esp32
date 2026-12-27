// Xem trạng thái nút 1: thả là 1, nhấn là 0

int nut1 = 26;      // D2

void setup() {
  Serial.begin(115200);
  pinMode(nut1, INPUT_PULLUP);
}

void loop() {
  int trangThai = digitalRead(nut1);
  Serial.println(trangThai);
  delay(200);
}
