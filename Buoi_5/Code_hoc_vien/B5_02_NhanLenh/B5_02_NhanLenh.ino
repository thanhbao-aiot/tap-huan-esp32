// Nhận lệnh từ Node-RED để bật tắt LED đỏ

#include <WiFi.h>
#include <PubSubClient.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char broker[] = "broker.emqx.io";
char clientID[] = "tramiot2027-XX";
char topicLenh[] = "tramiot2027/XX/den/lenh";
char topicTrangThai[] = "tramiot2027/XX/den/trangthai";

WiFiClient wifi;
PubSubClient mqtt(wifi);

int ledDo = 19;   // D12

void nhanTin(char* tenTopic, byte* noiDung, unsigned int doDai) {
  if (noiDung[0] == '1') {
    digitalWrite(ledDo, HIGH);
    mqtt.publish(topicTrangThai, "BAT");
  } else {
    digitalWrite(ledDo, LOW);
    mqtt.publish(topicTrangThai, "TAT");
  }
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
  pinMode(ledDo, OUTPUT);
  noiWiFi();
  mqtt.setServer(broker, 1883);
  mqtt.setCallback(nhanTin);
}

void loop() {
  noiMQTT();
  mqtt.loop();
}
