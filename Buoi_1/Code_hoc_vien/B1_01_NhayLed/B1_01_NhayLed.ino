// Nháy LED có sẵn trên board (chưa cắm shield)

void setup() {
  pinMode(2, OUTPUT);
}

void loop() {
  digitalWrite(2, HIGH);
  delay(1000);
  digitalWrite(2, LOW);
  delay(1000);
}
// void setup() {
//   Serial.begin(115200);
// }

// void loop() {
//   Serial.println(analogRead(2));
//   delay(200); 
// }