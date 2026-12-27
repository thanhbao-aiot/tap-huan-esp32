// Đề 3: đếm số người trong phòng, báo khi đầy

#include <WiFi.h>
#include <PubSubClient.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char broker[] = "broker.emqx.io";
char clientID[] = "tramiot2027-nhomXX";
char topicSoNguoi[] = "tramiot2027/nhomXX/songuoi";
char topicLenh[] = "tramiot2027/nhomXX/lenh";

WiFiClient wifi;
PubSubClient mqtt(wifi);

int nut1 = 26;        // D2, có người vào
int nut2 = 25;        // D3, có người ra
int coi = 16;         // D5
int soNguoi = 0;
int sucChua = 5;

void doiMau(int r, int g, int b) {
  analogWrite(13, r);   // D9
  analogWrite(23, g);   // D11
  analogWrite(5, b);    // D10
}

void capNhat() {
  if (soNguoi >= sucChua) {
    doiMau(255, 0, 0);
    tone(coi, 2000);
    delay(200);
    noTone(coi);
  } else {
    doiMau(0, 255, 0);
  }
  mqtt.publish(topicSoNguoi, String(soNguoi).c_str());
  Serial.println(soNguoi);
}

void nhanTin(char* tenTopic, byte* noiDung, unsigned int doDai) {
  String chu = "";
  for (int i = 0; i < doDai; i++) {
    chu += (char)noiDung[i];
  }
  int so = chu.toInt();
  Serial.print("Nhan lenh: ");
  Serial.println(so);

  soNguoi = 0;
  capNhat();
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
  pinMode(nut2, INPUT_PULLUP);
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

  if (digitalRead(nut1) == LOW) {
    soNguoi = soNguoi + 1;
    capNhat();
    delay(300);
  }

  if (digitalRead(nut2) == LOW && soNguoi > 0) {
    soNguoi = soNguoi - 1;
    capNhat();
    delay(300);
  }
}
