// Đề 2: nút gọi hỗ trợ, người trực xác nhận trên điện thoại

#include <WiFi.h>
#include <PubSubClient.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char broker[] = "broker.emqx.io";
char clientID[] = "tramiot2027-nhomXX";
char topicGoi[] = "tramiot2027/nhomXX/goi";
char topicLenh[] = "tramiot2027/nhomXX/lenh";

WiFiClient wifi;
PubSubClient mqtt(wifi);

int nut1 = 26;        // D2
int ledDo = 19;       // D12
int ledXanh = 18;     // D13
int coi = 16;         // D5

void nhanTin(char* tenTopic, byte* noiDung, unsigned int doDai) {
  String chu = "";
  for (int i = 0; i < doDai; i++) {
    chu += (char)noiDung[i];
  }
  int so = chu.toInt();
  Serial.print("Nhan lenh: ");
  Serial.println(so);

  if (so == 1) {
    digitalWrite(ledDo, LOW);
    digitalWrite(ledXanh, HIGH);
    mqtt.publish(topicGoi, "0");
    tone(coi, 2000);
    delay(200);
    noTone(coi);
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
  pinMode(nut1, INPUT_PULLUP);
  pinMode(ledDo, OUTPUT);
  pinMode(ledXanh, OUTPUT);
  pinMode(coi, OUTPUT);
  noiWiFi();
  mqtt.setServer(broker, 1883);
  mqtt.setCallback(nhanTin);
}

void loop() {
  noiMQTT();
  mqtt.loop();

  if (digitalRead(nut1) == LOW) {
    digitalWrite(ledDo, HIGH);
    digitalWrite(ledXanh, LOW);
    mqtt.publish(topicGoi, "1");
    Serial.println("Dang goi");
    delay(300);
  }
}
