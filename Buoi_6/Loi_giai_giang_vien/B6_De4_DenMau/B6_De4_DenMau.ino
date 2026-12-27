// Đề 4: đèn màu điều khiển từ điện thoại và từ nút nhấn

#include <WiFi.h>
#include <PubSubClient.h>

char tenWiFi[] = "TEN_WIFI";
char matKhau[] = "MAT_KHAU_WIFI";

char broker[] = "broker.emqx.io";
char clientID[] = "tramiot2027-nhomXX";
char topicDen[] = "tramiot2027/nhomXX/den";
char topicLenh[] = "tramiot2027/nhomXX/lenh";

WiFiClient wifi;
PubSubClient mqtt(wifi);

int nut1 = 26;        // D2
int cheDo = 0;        // 0 tắt, 1 đỏ, 2 xanh lá, 3 xanh dương

void doiMau(int r, int g, int b) {
  analogWrite(13, r);   // D9
  analogWrite(23, g);   // D11
  analogWrite(5, b);    // D10
}

void doiCheDo(int moi) {
  cheDo = moi;
  if (cheDo == 0) {
    doiMau(0, 0, 0);
  }
  if (cheDo == 1) {
    doiMau(255, 0, 0);
  }
  if (cheDo == 2) {
    doiMau(0, 255, 0);
  }
  if (cheDo == 3) {
    doiMau(0, 0, 255);
  }
  mqtt.publish(topicDen, String(cheDo).c_str());
}

void nhanTin(char* tenTopic, byte* noiDung, unsigned int doDai) {
  String chu = "";
  for (int i = 0; i < doDai; i++) {
    chu += (char)noiDung[i];
  }
  int so = chu.toInt();
  Serial.print("Nhan lenh: ");
  Serial.println(so);

  doiCheDo(so);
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
  pinMode(13, OUTPUT);
  pinMode(23, OUTPUT);
  pinMode(5, OUTPUT);
  noiWiFi();
  mqtt.setServer(broker, 1883);
  mqtt.setCallback(nhanTin);
}

void loop() {
  noiMQTT();
  mqtt.loop();

  if (digitalRead(nut1) == LOW) {
    if (cheDo == 3) {
      doiCheDo(0);
    } else {
      doiCheDo(cheDo + 1);
    }
    delay(300);
  }
}
