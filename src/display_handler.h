#pragma once
#include "config.h"

inline void drawDisplay() {
    u8g2.clearBuffer();
    u8g2.setFontMode(1);
    u8g2.setBitmapMode(1);

    if (digitalRead(SW1) == 0) {
        String ip = WiFi.localIP().toString();
        u8g2.setFont(u8g2_font_profont17_tr);
        u8g2.drawStr(3, 16, "DEVICE IP:");
        u8g2.drawLine(0, 20, 127, 20);
        u8g2.drawStr(3, 38, ip.c_str());
    } else {
        u8g2.drawLine(63, 0, 63, 63);
        u8g2.drawLine(0, 31, 127, 31);

        char soil_m_buf[16], temp_buf[16], soil_t_buf[16], hum_buf[16];
        snprintf(soil_m_buf, sizeof(soil_m_buf), "%.1f%%", soil_moisture);
        snprintf(temp_buf, sizeof(temp_buf), "%.1fC", temperature);
        snprintf(soil_t_buf, sizeof(soil_t_buf), "%.1fC", soil_temperature);
        snprintf(hum_buf, sizeof(hum_buf), "%.1f%%", humidity);

        u8g2.setFont(u8g2_font_6x10_tr);
        u8g2.drawStr(3, 11, "SOIL MOIS");
        u8g2.setFont(u8g2_font_profont15_tr);
        u8g2.drawStr(3, 26, soil_m_buf);

        u8g2.setFont(u8g2_font_6x10_tr);
        u8g2.drawStr(67, 11, "AIR TEMP");
        u8g2.setFont(u8g2_font_profont15_tr);
        u8g2.drawStr(67, 26, temp_buf);

        u8g2.setFont(u8g2_font_6x10_tr);
        u8g2.drawStr(3, 43, "SOIL TEMP");
        u8g2.setFont(u8g2_font_profont15_tr);
        u8g2.drawStr(3, 58, soil_t_buf);

        u8g2.setFont(u8g2_font_6x10_tr);
        u8g2.drawStr(67, 43, "HUMIDITY");
        u8g2.setFont(u8g2_font_profont15_tr);
        u8g2.drawStr(67, 58, hum_buf);
    }
    u8g2.sendBuffer();
}

inline void updateDisplay(uint8_t refresh_rate_hz) {
    static uint32_t last_refresh_tick = 0;
    if (millis() - last_refresh_tick >= (1000 / refresh_rate_hz)) {
        last_refresh_tick = millis();
        drawDisplay();
    }
}