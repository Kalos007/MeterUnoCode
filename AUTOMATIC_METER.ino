#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "EmonLib.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <EEPROM.h>
const char* ssid="UDUDU4";
const char* password="Bandity12";
const char* serverURL="https://f3771b85fc8d.ngrok-free.app/api/meter_number/0123456789/status";
const char* server2="https://f3771b85fc8d.ngrok-free.app/api/postUnit";
LiquidCrystal_I2C lcd(0x27,16,2);
EnergyMonitor emon;
#define vCalibration 74.3
#define currCalibration 0.50
#define EEPROM_SIZE 16
#define SERVER_UNITS_ADDR 0
#define RELAY1_PIN 14
#define RELAY2_PIN 12
#define LED_RED 26
#define LED_GREEN 27
float kWh=0;
unsigned long lastmillis=0;
unsigned long lastFetchTime=0;
const unsigned long fetchInterval=1000;
float finalUnits=0;
float serverUnits=0;
float serverWatts=0;
String bulbStatus="OFF";
void setup(){
Serial.begin(115200);
lcd.init();
lcd.backlight();
lcd.setCursor(3,0);lcd.print("IoT Energy");
lcd.setCursor(5,1);lcd.print("Meter");
delay(3000);
lcd.clear();
emon.voltage(35,vCalibration,1.7);
emon.current(34,currCalibration);
pinMode(RELAY1_PIN,OUTPUT);
pinMode(RELAY2_PIN,OUTPUT);
digitalWrite(RELAY1_PIN,LOW);
digitalWrite(RELAY2_PIN,LOW);
pinMode(LED_RED,OUTPUT);
pinMode(LED_GREEN,OUTPUT);
digitalWrite(LED_RED,LOW);
digitalWrite(LED_GREEN,LOW);
EEPROM.begin(EEPROM_SIZE);
EEPROM.get(SERVER_UNITS_ADDR,finalUnits);
Serial.println("Last saved finalUnits: "+String(finalUnits,3));
lcd.setCursor(0,0);lcd.print("Connecting......");
WiFi.begin(ssid,password);
while(WiFi.status()!=WL_CONNECTED){
delay(500);
lcd.setCursor(0,1);
lcd.print(".");
Serial.print(".");
}
lcd.clear();
lcd.setCursor(0,0);lcd.print("   Connected   ");
Serial.println("\nWiFi connected");
lastmillis=millis();
lastFetchTime=millis();
}
void loop(){
unsigned long currentMillis=millis();
emon.calcVI(20,2000);
kWh+=emon.apparentPower*(currentMillis-lastmillis)/3600000.0;
finalUnits-=emon.apparentPower*(currentMillis-lastmillis)/3600000.0;
if(finalUnits<0)finalUnits=0;
digitalWrite(RELAY2_PIN,(emon.apparentPower>100.0&&finalUnits>0)?HIGH:LOW);
// digitalWrite(RELAY1_PIN,(emon.apparentPower>100.0&&finalUnits>0)?HIGH:LOW);

if(currentMillis-lastFetchTime>=fetchInterval){
fetchFromServer();
lastFetchTime=currentMillis;
}
if(finalUnits<=0){
digitalWrite(RELAY1_PIN,LOW);
digitalWrite(RELAY2_PIN,LOW);
digitalWrite(LED_RED,HIGH);
digitalWrite(LED_GREEN,LOW);
}else{
digitalWrite(LED_RED,LOW);
digitalWrite(LED_GREEN,HIGH);
// digitalWrite(RELAY1_PIN,HIGH);
}
lastmillis=currentMillis;
}
void fetchFromServer(){
if(WiFi.status()!=WL_CONNECTED){return;}
HTTPClient http;
http.begin(serverURL);
int httpCode=http.GET();
if(httpCode==HTTP_CODE_OK){
String payload=http.getString();
StaticJsonDocument<300> doc;
DeserializationError error=deserializeJson(doc,payload);
if(!error){
bulbStatus=doc["data"]["bulb"].as<String>();
serverUnits=doc["data"]["units"];
serverWatts=doc["data"]["watts"];
finalUnits+=serverUnits;
EEPROM.put(SERVER_UNITS_ADDR,finalUnits);
EEPROM.commit();
Serial.println("Fetched from server: Bulb: "+bulbStatus+", Added Units: "+String(serverUnits,2)+", Total FinalUnits: "+String(finalUnits,2));
if(finalUnits>0){
digitalWrite(RELAY1_PIN,bulbStatus.equalsIgnoreCase("on")?HIGH:LOW);
}else{
digitalWrite(RELAY1_PIN,LOW);
}
lcd.clear();
lcd.setCursor(0,0);
lcd.print("Volt:");
lcd.print(emon.Vrms,2);
lcd.setCursor(0,1);
lcd.print("Unit:");
lcd.print(finalUnits,2);
sendDataToServer(finalUnits,emon.apparentPower);
}else{
Serial.println("JSON parse error");
lcd.setCursor(0,1);
lcd.print("JSON parse error   ");
}
}else{
Serial.print("HTTP GET failed, code: ");
Serial.println(httpCode);
}
http.end();
}
void sendDataToServer(float units,float watts){
if(WiFi.status()!=WL_CONNECTED)return;
HTTPClient http;
http.begin(server2);
http.addHeader("Content-Type","application/json");
StaticJsonDocument<200> doc;
doc["units"]=units;
doc["watts"]=watts;
String jsonStr;
serializeJson(doc,jsonStr);
int httpResponseCode=http.POST(jsonStr);
if(httpResponseCode>0){
Serial.println("Data sent to server2: "+jsonStr);
Serial.println("HTTP Response code: "+String(httpResponseCode));
}else{
Serial.println("Error sending data: "+String(httpResponseCode));
}
http.end();
}