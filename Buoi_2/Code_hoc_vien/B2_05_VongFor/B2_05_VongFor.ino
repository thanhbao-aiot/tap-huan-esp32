// LED đỏ nháy 3 lần, nghỉ 2 giây rồi lặp lại

int ledDo = 19;     // D12

void setup() {
  Serial.begin(115200);
  pinMode(ledDo, OUTPUT);
}

void loop() {
  for (int i = 0; i < 3; i++) {
    Serial.println(i);
    digitalWrite(ledDo, HIGH);
    delay(300);
    digitalWrite(ledDo, LOW);
    delay(300);
  }

  delay(2000);
}
