#include <Arduino.h>
#include <WiFi.h>
#include "websocket_comm.h"

const char *WIFI_SSID = "samukospot";
const char *WIFI_PASSWORD = "samuko312";

unsigned long sensorUpdateTime;

void setup()
{
  // put your setup code here, to run once:
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED)
  {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(500);
    Serial.print(".");
  }

  digitalWrite(LED_BUILTIN, LOW);

  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  //------- initialize webSocketServer ---------//
  webSocketServer.begin(); // start websocket
  webSocketServer.onEvent(webSocketEvent);
  //--------------------------------------------//

  Serial.println("Server has started");
  sensorUpdateTime = millis();
}

void loop()
{
  webSocketServer.loop();

  while (WiFi.status() != WL_CONNECTED)
  {
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(500);
    Serial.print(".");
  }

  //--------- put your main code here, to run repeatedly ----------//

  if ((millis() - sensorUpdateTime) >= 50)
  {
    // Serial.println("Reading Sensors");
    sensorA = (float)random(100, 1000) / 100.0;
    sensorB = (float)random(100, 1000) / 100.0;
    sensorC = (float)random(100, 1000) / 100.0;

    sensorUpdateTime = millis();
  }

  //----------------------------------------------------------------//

  
}