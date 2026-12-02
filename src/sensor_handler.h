#pragma once
#include "config.h"
#include "mqtt_handler.h"

inline void initSensors()
{
    dht.begin();
    ds18b20.begin();
    pinMode(SOILM_PIN, INPUT);
}

inline bool readSensors(uint8_t sample_s)
{
    static uint32_t last_sample_tick = 0;
    uint32_t current_tick = millis();

    if (current_tick - last_sample_tick < (sample_s * 1000))
        return false;

    last_sample_tick = current_tick;

    uint16_t raw = analogRead(SOILM_PIN);
    const uint16_t AIR_VAL = 3500;
    const uint16_t WATER_VAL = 1500;
    int moisture_percent = map(raw, AIR_VAL, WATER_VAL, 0, 100);
    soil_moisture = (float)constrain(moisture_percent, 0, 100);

    float temp_read = dht.readTemperature();
    float hum_read = dht.readHumidity();
    if (!isnan(temp_read))
        temperature = temp_read;
    else
        Serial.println("ERROR: DHT11 temperature read failed");
    if (!isnan(hum_read))
        humidity = hum_read;
    else
        Serial.println("ERROR: DHT11 humidity read failed");

    ds18b20.requestTemperatures();
    float soil_temp_read = ds18b20.getTempCByIndex(0);
    if (soil_temp_read != 85.0 && soil_temp_read > -55.0 && soil_temp_read < 125.0)
        soil_temperature = soil_temp_read;
    else
        Serial.println("ERROR: DS18B20 temperature read failed");

    Serial.printf("Sensor | soil_moisture=%.1f%% (ADC=%u) | air_temp=%.1fC | humidity=%.1f%% | soil_temp=%.1fC\n",
                  soil_moisture, raw, temperature, humidity, soil_temperature);
    return true;
}