// Đề 5: quạt tự động theo nhiệt độ, LED đỏ thay cho quạt

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char broker[] = "broker.emqx.io";
char clientID[] = "tramiot2027-nhomXX";
char topicNhietDo[] = "tramiot2027/nhomXX/nhietdo";
char topicQuat[] = "tramiot2027/nhomXX/quat";
char topicLenh[] = "tramiot2027/nhomXX/lenh";

WiFiClient wifi;
PubSubClient mqtt(wifi);

DHT dht(17, DHT11);   // D4
int ledDo = 19;       // D12, thay cho quạt
int cheDo = 2;        // 0 tắt, 1 bật, 2 tự động
int nguong = 30;
unsigned long lanGui = 0;

void nhanTin(char* tenTopic, byte* noiDung, unsigned int doDai) {
  String chu = "";
  for (int i = 0; i < doDai; i++) {
    chu += (char)noiDung[i];
  }
  int so = chu.toInt();
  Serial.print("Nhan lenh: ");
  Serial.println(so);

  cheDo = so;
  lanGui = 0;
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
  pinMode(ledDo, OUTPUT);
  noiWiFi();
  mqtt.setServer(broker, 1883);
  mqtt.setCallback(nhanTin);
}

void loop() {
  noiMQTT();
  mqtt.loop();

  if (millis() - lanGui > 5000) {
    lanGui = millis();
    float nhietDo = dht.readTemperature();
    int quat = cheDo;

    if (cheDo == 2) {
      if (nhietDo > nguong) {
        quat = 1;
      } else {
        quat = 0;
      }
    }

    digitalWrite(ledDo, quat);
    mqtt.publish(topicNhietDo, String(nhietDo).c_str());
    mqtt.publish(topicQuat, String(quat).c_str());
    Serial.println(nhietDo);
  }
}
