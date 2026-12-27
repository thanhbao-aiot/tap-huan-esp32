// Chuông cửa: nhấn nút 1 thì đèn nháy, còi kêu, màn hình đếm số lần
// Nút 2: đưa số đếm về 0

int nut1 = 26;      // D2
int nut2 = 25;      // D3
int ledDo = 19;     // D12
int coi = 16;       // D5
int soLan = 0;

void setup() {
  Serial.begin(115200);
  pinMode(nut1, INPUT_PULLUP);
  pinMode(nut2, INPUT_PULLUP);
  pinMode(ledDo, OUTPUT);
  pinMode(coi, OUTPUT);
}

void loop() {
  if (digitalRead(nut1) == LOW) {
    soLan = soLan + 1;
    Serial.print("So lan nhan: ");
    Serial.println(soLan);

    // Ding dong 2 lần, đèn nháy theo
    for (int i = 0; i < 2; i++) {
      digitalWrite(ledDo, HIGH);
      tone(coi, 1000);
      delay(200);
      digitalWrite(ledDo, LOW);
      tone(coi, 700);
      delay(300);
    }
    noTone(coi);
  }

  if (digitalRead(nut2) == LOW) {
    soLan = 0;
    Serial.println("Da xoa so dem");
    delay(300);
  }
}
