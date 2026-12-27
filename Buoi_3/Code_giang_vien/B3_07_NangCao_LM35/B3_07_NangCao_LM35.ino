// So sánh nhiệt độ của LM35 và DHT11

#include <DHT.h>

DHT dht(17, DHT11);       // D4
int lm35 = 35;            // A2

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  delay(2000);
  float t1 = dht.readTemperature();
  float t2 = analogReadMilliVolts(lm35) / 10.0;   // 10 mV là 1 độ C

  Serial.print("DHT11: ");
  Serial.print(t1);
  Serial.print("   LM35: ");
  Serial.println(t2);
}
