// Ba mức nhiệt độ: xanh lá, vàng, đỏ

#include <DHT.h>

DHT dht(17, DHT11);       // D4
int chanDo = 13;          // D9
int chanXanhLa = 23;      // D11
int chanXanhDuong = 5;    // D10

void doiMau(int r, int g, int b) {
  analogWrite(chanDo, r);
  analogWrite(chanXanhLa, g);
  analogWrite(chanXanhDuong, b);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(chanDo, OUTPUT);
  pinMode(chanXanhLa, OUTPUT);
  pinMode(chanXanhDuong, OUTPUT);
}

void loop() {
  delay(2000);
  float nhietDo = dht.readTemperature();
  Serial.println(nhietDo);

  if (nhietDo > 32) {
    doiMau(255, 0, 0);
  } else if (nhietDo > 28) {
    doiMau(255, 255, 0);
  } else {
    doiMau(0, 255, 0);
  }
}
