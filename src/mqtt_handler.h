#pragma once
#include "config.h"

const char *mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

const char *TOPIC_DATA = "smartgarden/data";
const char *TOPIC_CONTROL_MODE = "smartgarden/control/mode";
const char *TOPIC_CONTROL_PUMP = "smartgarden/control/pump";

// Callback
inline void mqttCallback(char *topic, byte *payload, unsigned int length)
{
    String message;
    for (unsigned int i = 0; i < length; i++)
    {
        message += (char)payload[i];
    }

    if (String(topic) == TOPIC_CONTROL_MODE)
    {
        auto_mode = message.toInt();
    }
    else if (String(topic) == TOPIC_CONTROL_PUMP)
    {
        if (!auto_mode)
        {
            manual_pump_cmd = message.toInt();
        }
    }
}

// MQTT Server & Callback
inline void setupMQTT()
{
    mqttClient.setServer(mqtt_server, mqtt_port);
    mqttClient.setCallback(mqttCallback);
}

// Reconnect
inline void reconnectMQTT()
{
    static uint32_t last_reconnect = 0;
    if (!mqttClient.connected() && millis() - last_reconnect > 5000)
    {
        last_reconnect = millis();
        String clientId = "ESP32-SmartGarden-" + String(random(0xffff), HEX);
        if (mqttClient.connect(clientId.c_str()))
        {
            Serial.println("MQTT connected to broker");
            mqttClient.subscribe(TOPIC_CONTROL_MODE);
            mqttClient.subscribe(TOPIC_CONTROL_PUMP);
        }
        else
        {
            Serial.printf("ERROR: MQTT connection failed, state=%d\n", mqttClient.state());
        }
    }
}

// Publish
inline void publishMQTTData()
{
    String jsonPayload = "{";
    jsonPayload += "\"temp\":" + String(temperature, 1) + ",";
    jsonPayload += "\"soil_temp\":" + String(soil_temperature, 1) + ",";
    jsonPayload += "\"soil_mois\":" + String(soil_moisture, 1) + ",";
    jsonPayload += "\"hum\":" + String(humidity, 1) + ",";
    jsonPayload += "\"auto_mode\":" + String(auto_mode) + ",";
    jsonPayload += "\"pump_state\":" + String(pump_state);
    jsonPayload += "}";

    if (!mqttClient.connected())
    {
        Serial.printf("MQTT packet not sent: broker disconnected (state=%d)\n", mqttClient.state());
        return;
    }

    Serial.printf("MQTT publish | topic=%s | payload=%s\n", TOPIC_DATA, jsonPayload.c_str());
    if (mqttClient.publish(TOPIC_DATA, jsonPayload.c_str()))
        Serial.println("MQTT publish successful");
    else
        Serial.println("ERROR: MQTT publish failed");
}

// Loop
inline void handleMQTTLoop()
{
    if (!mqttClient.connected())
    {
        reconnectMQTT();
    }
    mqttClient.loop();
}