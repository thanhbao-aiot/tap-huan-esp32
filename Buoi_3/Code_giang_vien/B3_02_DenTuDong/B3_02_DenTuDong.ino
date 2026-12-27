// Trời tối thì LED đỏ tự sáng

int cambien = 4;    // A1
int ledDo = 19;     // D12
int nguong = 1500;

void setup() {
  Serial.begin(115200);
  pinMode(ledDo, OUTPUT);
}

void loop() {
  int anhSang = analogRead(cambien);
  Serial.println(anhSang);

  if (anhSang < nguong) {
    digitalWrite(ledDo, HIGH);
  } else {
    digitalWrite(ledDo, LOW);
  }
  delay(300);
}
