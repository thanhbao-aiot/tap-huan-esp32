// Trạm giám sát: nóng quá ngưỡng thì đèn đỏ, còi kêu

#include <DHT.h>

DHT dht(17, DHT11);       // D4
int chanDo = 13;          // D9
int chanXanhLa = 23;      // D11
int chanXanhDuong = 5;    // D10
int coi = 16;             // D5
float nguong = 30;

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
  float nhietDo = dht.readTemperature();
  float doAm = dht.readHumidity();

  Serial.print("Nhiet do: ");
  Serial.println(nhietDo);
  Serial.print("Do am: ");
  Serial.println(doAm);

  if (nhietDo > nguong) {
    doiMau(255, 0, 0);
    baoDong(3);
  } else {
    doiMau(0, 255, 0);
  }
}
