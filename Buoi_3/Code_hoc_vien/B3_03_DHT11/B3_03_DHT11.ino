// Đọc nhiệt độ, độ ẩm mỗi 2 giây

#include <DHT.h>

DHT dht(17, DHT11);   // D4

void setup() {
  Serial.begin(115200);
  dht.begin();
}

void loop() {
  delay(2000);
  float nhietDo = dht.readTemperature();
  float doAm = dht.readHumidity();

  Serial.print("Nhiet do: ");
  Serial.println(nhietDo);
  Serial.print("Do am: ");
  Serial.println(doAm);
}
