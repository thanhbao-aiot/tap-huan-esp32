// Khung mẫu buổi 6: thêm phần của nhóm bạn vào 5 chỗ có số thứ tự

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char broker[] = "broker.emqx.io";
char clientID[] = "tramiot2027-nhomXX";
char topicNhietDo[] = "tramiot2027/nhomXX/nhietdo";
char topicLenh[] = "tramiot2027/nhomXX/lenh";

WiFiClient wifi;
PubSubClient mqtt(wifi);

DHT dht(17, DHT11);   // D4
unsigned long lanGui = 0;
// 1. Thêm chân, biến và topic của nhóm bạn

void nhanTin(char* tenTopic, byte* noiDung, unsigned int doDai) {
  String chu = "";
  for (int i = 0; i < doDai; i++) {
    chu += (char)noiDung[i];
  }
  int so = chu.toInt();
  Serial.print("Nhan lenh: ");
  Serial.println(so);

  // 2. Làm gì khi nhận được số này?
}

void noiWiFi() {
  WiFi.begin(tenWiFi, matKhau);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Da co WiFi");
}

void noiMQTT() {
  while (!mqtt.connected()) {
    if (mqtt.connect(clientID)) {
      Serial.println("Da noi broker");
      mqtt.subscribe(topicLenh);
    } else {
      Serial.print("Loi MQTT: ");
      Serial.println(mqtt.state());
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  // 3. Thêm pinMode
  noiWiFi();
  mqtt.setServer(broker, 1883);
  mqtt.setCallback(nhanTin);
}

void loop() {
  noiMQTT();
  mqtt.loop();

  // 4. Đọc nút nhấn (nếu có)

  if (millis() - lanGui > 5000) {
    lanGui = millis();
    // 5. Đọc cảm biến, điều khiển đèn còi, gửi số đo
    float nhietDo = dht.readTemperature();
    mqtt.publish(topicNhietDo, String(nhietDo).c_str());
    Serial.println(nhietDo);
  }
}
