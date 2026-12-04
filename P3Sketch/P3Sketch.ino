#include <WiFiS3.h>
#include <WiFiUdp.h>

#define pressure_pin A0
#define CLK_PIN 12
#define DT_PIN 13
const int SW_Pin = 2;

int currentStateCLK;
int lastStateCLK;
bool pressed=false;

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
  if (sensorVal >= 505) {
    udp.beginPacket(godotIP, godotPort);
    udp.print("Forward");
    udp.endPacket();
    pressed = true;
  }
  else if (sensorVal < 490) { 
    udp.beginPacket(godotIP, godotPort);
    udp.print("Stop");
    udp.endPacket();
    pressed = false;
  }
  currentStateCLK = digitalRead(CLK_PIN);
  if (currentStateCLK != lastStateCLK && currentStateCLK == LOW) {
    udp.beginPacket(godotIP, godotPort);
    if (digitalRead(DT_PIN) == HIGH) {
      udp.print("L");
    } else {
      udp.print("R");
    }
    udp.endPacket();
  }
  lastStateCLK = currentStateCLK;
}