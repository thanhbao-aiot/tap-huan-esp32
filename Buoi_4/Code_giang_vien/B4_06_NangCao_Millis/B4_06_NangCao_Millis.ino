// Kiểm tra ngưỡng mỗi 2 giây, gửi lên ThingSpeak mỗi 20 giây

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
unsigned long lanGui = 0;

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

  delay(2000);
  float nhietDo = dht.readTemperature();
  float doAm = dht.readHumidity();

  if (nhietDo > nguong) {
    doiMau(255, 0, 0);
  } else {
    doiMau(0, 255, 0);
  }

  if (millis() - lanGui > 20000) {
    lanGui = millis();
    String goiTin = "field1=" + String(nhietDo) + "&field2=" + String(doAm);
    mqtt.publish(topic, goiTin.c_str());
    Serial.println(goiTin);
  }
}
