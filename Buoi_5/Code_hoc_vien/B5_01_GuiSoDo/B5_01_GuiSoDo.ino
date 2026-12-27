// Gửi nhiệt độ, độ ẩm lên broker công cộng, mỗi 5 giây

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char broker[] = "broker.emqx.io";
char clientID[] = "tramiot2027-XX";
char topicNhietDo[] = "tramiot2027/XX/nhietdo";
char topicDoAm[] = "tramiot2027/XX/doam";

WiFiClient wifi;
PubSubClient mqtt(wifi);

DHT dht(17, DHT11);   // D4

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
  noiWiFi();
  mqtt.setServer(broker, 1883);
}

void loop() {
  noiMQTT();
  mqtt.loop();

  float nhietDo = dht.readTemperature();
  float doAm = dht.readHumidity();

  mqtt.publish(topicNhietDo, String(nhietDo).c_str());
  mqtt.publish(topicDoAm, String(doAm).c_str());
  Serial.println(nhietDo);

  delay(5000);
}
