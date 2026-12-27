// Nâng cao: tín hiệu SOS (3 ngắn, 3 dài, 3 ngắn)
// Dùng vòng lặp for, sẽ học kỹ ở buổi 2

int led = 19;       // D12
int ngan = 200;
int dai = 600;

void setup() {
  pinMode(led, OUTPUT);
}

void loop() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(led, HIGH);
    delay(ngan);
    digitalWrite(led, LOW);
    delay(ngan);
  }

  for (int i = 0; i < 3; i++) {
    digitalWrite(led, HIGH);
    delay(dai);
    digitalWrite(led, LOW);
    delay(ngan);
  }

  for (int i = 0; i < 3; i++) {
    digitalWrite(led, HIGH);
    delay(ngan);
    digitalWrite(led, LOW);
    delay(ngan);
  }

  delay(2000);
}
