#include <M5Core2.h>
#include <WiFi.h>
#include <ThingSpeak.h>

#include "secrets.h"

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;

WiFiClient client;

unsigned long channelID = SECRET_CH_ID;
const char *writeAPIKey = SECRET_WRITE_APIKEY;

unsigned long lastTime = 0;
const unsigned long timerDelay = 60000;   // 60 seconds

void connectWiFi();

void setup()
{
  M5.begin();

  Serial.begin(115200);

  M5.Lcd.setTextSize(2);
  M5.Lcd.setCursor(20,20);
  M5.Lcd.println("Connecting...");

  connectWiFi();

  ThingSpeak.begin(client);
}

void loop()
{
  M5.update();

  if (millis() - lastTime >= timerDelay)
  {
    lastTime = millis();

    if (WiFi.status() != WL_CONNECTED)
    {
      connectWiFi();
    }

    int wifiStrength = WiFi.RSSI();

    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setCursor(20,20);
    M5.Lcd.setTextColor(WHITE);

    M5.Lcd.println("ThingSpeak Demo");
    M5.Lcd.println("");
    M5.Lcd.print("WiFi RSSI:");
    M5.Lcd.print(" ");
    M5.Lcd.print(wifiStrength);
    M5.Lcd.println(" dBm");

    ThingSpeak.setField(1, wifiStrength);

    int response = ThingSpeak.writeFields(channelID, writeAPIKey);

    if(response == 200)
    {
      Serial.println("Upload Successful");

      M5.Lcd.println("");
      M5.Lcd.println("Upload Success!");
    }
    else
    {
      Serial.print("Error Code: ");
      Serial.println(response);

      M5.Lcd.println("");
      M5.Lcd.println("Upload Failed");
    }
  }
}

void connectWiFi()
{
  WiFi.begin(ssid, pass);

  while(WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");
}