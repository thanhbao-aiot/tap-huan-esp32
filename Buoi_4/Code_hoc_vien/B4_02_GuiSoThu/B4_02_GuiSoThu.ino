// Gửi một số tăng dần lên ThingSpeak bằng MQTT, mỗi 20 giây

#include <WiFi.h>
#include <PubSubClient.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char clientID[] = "CLIENT_ID";
char username[] = "USERNAME";
char password[] = "PASSWORD";
char topic[] = "channels/MA_KENH/publish";

WiFiClient wifi;
PubSubClient mqtt(wifi);

int dem = 0;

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
  noiWiFi();
  mqtt.setServer("mqtt3.thingspeak.com", 1883);
  mqtt.setKeepAlive(60);
}

void loop() {
  noiMQTT();
  mqtt.loop();

  dem = dem + 1;
  String goiTin = "field1=" + String(dem);
  mqtt.publish(topic, goiTin.c_str());
  Serial.println(goiTin);

  delay(20000);
}
