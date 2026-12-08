#include <WiFiS3.h>
#include <WiFiUdp.h>

#define pressure_pin A0
#define CLK_PIN 12
#define DT_PIN 13
const int SW_Pin = 2;

int currentStateCLK;
int lastStateCLK;
bool pressed=false;
int rotVal;

char ssid[] = "TheRez";
char pass[] = "DaCr1b!!";
IPAddress godotIP(10,0,0,109); 
unsigned int godotPort = 4242;
WiFiUDP udp;

void setup() {
  Serial.begin(9600);
  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    delay(1000);
  }
  udp.begin(godotPort);
  pinMode(CLK_PIN, INPUT_PULLUP);
  pinMode(DT_PIN, INPUT_PULLUP);
  lastStateCLK = digitalRead(CLK_PIN);
}

void loop() {
  int sensorVal = analogRead(pressure_pin);
  if (sensorVal >= 505 && !pressed) {
    udp.beginPacket(godotIP, godotPort);
    udp.print("Forward");
    Serial.println("cologne");
    udp.endPacket();
    pressed = true;
  }
  else if (sensorVal < 504 && pressed) {
    udp.beginPacket(godotIP, godotPort);
    udp.print("Stop");
    Serial.println("cool");
    udp.endPacket();
    pressed = false;
  }
  currentStateCLK = digitalRead(CLK_PIN);
  if (currentStateCLK != lastStateCLK && currentStateCLK == LOW) {
    int dtValue = digitalRead(DT_PIN); 
    if (dtValue == HIGH) {
      Serial.println("call");
      rotVal=1;
    } else {
      Serial.println("ball");
      rotVal=2;
    }
    udp.beginPacket(godotIP, godotPort);
    if (rotVal==1){
      udp.print("L");
    } else {
      udp.print("R");
    }
    udp.endPacket();
  }
  lastStateCLK = currentStateCLK;
}