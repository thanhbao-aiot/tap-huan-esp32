// Còi kêu , nghỉ 2 giây rồi lặp lại

int coi = 16;       // D5

void setup() {
  pinMode(coi, OUTPUT);
}

void loop() {
  tone(coi, 1000);
  delay(300);
  tone(coi, 700);
  delay(500);
  noTone(coi);

  delay(2000);
}
