#include "config.h"
#include "sensor_handler.h"
#include "display_handler.h"
#include "web_handler.h"
#include "mqtt_handler.h"

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
DHT dht(DHT11_PIN, DHT11);
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);
WebServer server(80);
WiFiClient espClient;
PubSubClient mqttClient(espClient);

float soil_moisture = 0.0, soil_temperature = 0.0, temperature = 0.0, humidity = 0.0;
bool auto_mode = true, pump_state = false, manual_pump_cmd = false;

void autoModeLogic()
{
    float dry_threshold = BASE_DRY_THRESHOLD;
    if (temperature >= HOT_TEMP)
        dry_threshold += 5.0f;
    if (humidity <= LOW_HUMIDITY)
        dry_threshold += 5.0f;

    if (soil_moisture < dry_threshold)
        pump_state = true;
    else if (soil_moisture >= WET_THRESHOLD)
        pump_state = false;
}

void setup()
{
    Serial.begin(115200);
    pinMode(SW1, INPUT_PULLUP);
    pinMode(RELAY_PIN, OUTPUT);
    digitalWrite(RELAY_PIN, LOW);

    u8g2.begin();
    initSensors();
    setupWiFi();
    setupWebServer();
    setupMQTT();
}

void loop()
{
    server.handleClient();
    handleMQTTLoop();

    bool new_sensor_data = readSensors(2);

    if (auto_mode)
        autoModeLogic();
    else
        pump_state = manual_pump_cmd;

    digitalWrite(RELAY_PIN, pump_state);
    if (new_sensor_data)
        publishMQTTData();
    updateDisplay(10);
}