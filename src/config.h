#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <U8g2lib.h>
#include <DHT.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <PubSubClient.h>

// PINOUT
#define SOILM_PIN       34
#define SW1             0
#define DHT11_PIN       4
#define RELAY_PIN       5
#define ONE_WIRE_BUS    25

// THRESHOLD
#define BASE_DRY_THRESHOLD   35.0f
#define WET_THRESHOLD        50.0f
#define HOT_TEMP             32.0f
#define LOW_HUMIDITY         35.0f

// OBJECT 
extern U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2;
extern DHT dht;
extern OneWire oneWire;
extern DallasTemperature ds18b20;
extern WebServer server;
extern WiFiClient espClient;
extern PubSubClient mqttClient;

// VARIABEL DATA 
extern float soil_moisture;
extern float soil_temperature;
extern float temperature;
extern float humidity;

extern bool auto_mode;
extern bool pump_state;
extern bool manual_pump_cmd;

const char* ssid = "POCO X3 GT";     
const char* password = "ayamayam";    