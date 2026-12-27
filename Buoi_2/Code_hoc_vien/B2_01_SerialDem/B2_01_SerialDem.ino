// Board gửi số đếm lên máy tính mỗi giây

int dem = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("Xin chao, toi la ESP32");
}

void loop() {
  dem = dem + 1;
  Serial.print("So dem: ");
  Serial.println(dem);
  delay(1000);
}
