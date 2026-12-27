// Gửi thêm field3: 1 là vượt ngưỡng, 0 là bình thường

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

DHT dht(17, DHT11);       // D4
int chanDo = 13;          // D9
int chanXanhLa = 23;      // D11
int chanXanhDuong = 5;    // D10
float nguong = 30;
int canhBao = 0;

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

void doiMau(int r, int g, int b) {
  analogWrite(chanDo, r);
  analogWrite(chanXanhLa, g);
  analogWrite(chanXanhDuong, b);
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(chanDo, OUTPUT);
  pinMode(chanXanhLa, OUTPUT);
  pinMode(chanXanhDuong, OUTPUT);
  noiWiFi();
  mqtt.setServer("mqtt3.thingspeak.com", 1883);
  mqtt.setKeepAlive(60);
}

void loop() {
  noiMQTT();
  mqtt.loop();

  float nhietDo = dht.readTemperature();
  float doAm = dht.readHumidity();

  if (nhietDo > nguong) {
    canhBao = 1;
    doiMau(255, 0, 0);
  } else {
    canhBao = 0;
    doiMau(0, 255, 0);
  }

  String goiTin = "field1=" + String(nhietDo) + "&field2=" + String(doAm) + "&field3=" + String(canhBao);
  mqtt.publish(topic, goiTin.c_str());
  Serial.println(goiTin);

  delay(20000);
}
