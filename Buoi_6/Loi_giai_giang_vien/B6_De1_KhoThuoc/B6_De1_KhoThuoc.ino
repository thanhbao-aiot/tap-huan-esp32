// Đề 1: giám sát kho thuốc, ngưỡng nhiệt độ chỉnh từ điện thoại

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char broker[] = "broker.emqx.io";
char clientID[] = "tramiot2027-nhomXX";
char topicNhietDo[] = "tramiot2027/nhomXX/nhietdo";
char topicDoAm[] = "tramiot2027/nhomXX/doam";
char topicCanhBao[] = "tramiot2027/nhomXX/canhbao";
char topicLenh[] = "tramiot2027/nhomXX/lenh";

WiFiClient wifi;
PubSubClient mqtt(wifi);

DHT dht(17, DHT11);   // D4
int coi = 16;         // D5
int nguong = 30;
unsigned long lanGui = 0;

void doiMau(int r, int g, int b) {
  analogWrite(13, r);   // D9
  analogWrite(23, g);   // D11
  analogWrite(5, b);    // D10
}

void nhanTin(char* tenTopic, byte* noiDung, unsigned int doDai) {
  String chu = "";
  for (int i = 0; i < doDai; i++) {
    chu += (char)noiDung[i];
  }
  int so = chu.toInt();
  Serial.print("Nhan lenh: ");
  Serial.println(so);

  nguong = so;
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
  pinMode(13, OUTPUT);
  pinMode(23, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(coi, OUTPUT);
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
    float doAm = dht.readHumidity();
    int canhBao = 0;

    if (nhietDo > nguong) {
      canhBao = 1;
      doiMau(255, 0, 0);
      tone(coi, 2000);
      delay(200);
      noTone(coi);
    } else {
      doiMau(0, 255, 0);
    }

    mqtt.publish(topicNhietDo, String(nhietDo).c_str());
    mqtt.publish(topicDoAm, String(doAm).c_str());
    mqtt.publish(topicCanhBao, String(canhBao).c_str());
    Serial.println(nhietDo);
  }
}
