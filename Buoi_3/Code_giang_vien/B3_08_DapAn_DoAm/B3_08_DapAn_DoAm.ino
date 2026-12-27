// Độ ẩm vượt ngưỡng thì đèn xanh dương, còi kêu 2 tiếng

#include <DHT.h>

DHT dht(17, DHT11);       // D4
int chanDo = 13;          // D9
int chanXanhLa = 23;      // D11
int chanXanhDuong = 5;    // D10
int coi = 16;             // D5
float nguongAm = 80;

void doiMau(int r, int g, int b) {
  analogWrite(chanDo, r);
  analogWrite(chanXanhLa, g);
  analogWrite(chanXanhDuong, b);
}

void baoDong(int soLan) {
  for (int i = 0; i < soLan; i++) {
    tone(coi, 1000);
    delay(200);
    noTone(coi);
    delay(200);
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(chanDo, OUTPUT);
  pinMode(chanXanhLa, OUTPUT);
  pinMode(chanXanhDuong, OUTPUT);
  pinMode(coi, OUTPUT);
}

void loop() {
  delay(2000);
  float doAm = dht.readHumidity();
  Serial.print("Do am: ");
  Serial.println(doAm);

  if (doAm > nguongAm) {
    doiMau(0, 0, 255);
    baoDong(2);
  } else {
    doiMau(0, 255, 0);
  }
}
