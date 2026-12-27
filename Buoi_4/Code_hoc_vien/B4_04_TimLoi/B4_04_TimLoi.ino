// Bài tìm lỗi: chương trình có 3 chỗ sai, dữ liệu không lên đúng biểu đồ

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char clientID[] = "CLIENT_ID";
char username[] = "USERNAME";
char password[] = "PASSWORD";
char topic[] = "channels/MA_KENH/publish";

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
    if (mqtt.connect(clientID, username, password)) {
      Serial.println("Da noi ThingSpeak");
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
  mqtt.setServer("thingspeak.com", 1883);
  mqtt.setKeepAlive(60);
}

void loop() {
  noiMQTT();
  mqtt.loop();

  float nhietDo = dht.readTemperature();
  float doAm = dht.readHumidity();

  String goiTin = "field1=" + String(nhietDo) + "field2=" + String(doAm);
  mqtt.publish(topic, goiTin.c_str());
  Serial.println(goiTin);

  delay(2000);
}
