#pragma once
#include "config.h"

const char HTML_INDEX[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Smart Garden Monitor</title>
<style>
body{
    background:#0f172a;
    color:white;
    font-family:Arial, sans-serif;
    text-align:center;
    margin:0;
    padding:20px;
}
h1{
    margin-bottom:30px;
}
.container{
    display:flex;
    flex-wrap:wrap;
    justify-content:center;
    gap:20px;
}
.card{
    background:#1e293b;
    width:220px;
    padding:20px;
    border-radius:20px;
    box-shadow:0 0 20px rgba(0,0,0,0.3);
}
.label{
    font-size:16px;
    opacity:0.8;
}
.value{
    font-size:36px;
    margin-top:10px;
    font-weight:bold;
}
.unit{
    font-size:18px;
}
.footer{
    margin-top:40px;
    opacity:0.6;
}
.control-card{
    width:480px;
}
.control-row{
    display:flex;
    justify-content:space-between;
    align-items:center;
    padding:15px 0;
    border-bottom:1px solid rgba(255,255,255,0.1);
}
.control-row:last-child{
    border-bottom:none;
}
.control-label{
    font-size:18px;
    font-weight:bold;
}
.switch{
    position:relative;
    display:inline-block;
    width:60px;
    height:34px;
}
.switch input{
    opacity:0;
    width:0;
    height:0;
}
.slider{
    position:absolute;
    cursor:pointer;
    top:0;
    left:0;
    right:0;
    bottom:0;
    background-color:#475569;
    transition:.3s;
    border-radius:34px;
}
.slider:before{
    position:absolute;
    content:"";
    height:26px;
    width:26px;
    left:4px;
    bottom:4px;
    background-color:white;
    transition:.3s;
    border-radius:50%;
}
input:checked + .slider{
    background-color:#22c55e;
}
input:checked + .slider:before{
    transform:translateX(26px);
}
.switch input:disabled + .slider{
    opacity:0.4;
    cursor:not-allowed;
}
</style>
</head>
<body>
<h1>༄˖°.🍃.ೃ࿔*:･ Smart Garden Monitor</h1>
<div class="container">
    <div class="card">
        <div class="label">Air Temp</div>
        <div class="value"><span id="temp">0</span><span class="unit">°C</span></div>
    </div>
    <div class="card">
        <div class="label">Soil Temp</div>
        <div class="value"><span id="soil_temp">0</span><span class="unit">°C</span></div>
    </div>
    <div class="card">
        <div class="label">Soil Moisture</div>
        <div class="value"><span id="soil_moisture">0</span><span class="unit">%</span></div>
    </div>
    <div class="card">
        <div class="label">Humidity</div>
        <div class="value"><span id="humidity">0</span><span class="unit">%</span></div>
    </div>
    <div class="card control-card">
        <div class="control-row">
            <div class="control-label">AUTO MODE</div>
            <label class="switch">
                <input type="checkbox" id="auto_mode" onchange="setMode()">
                <span class="slider"></span>
            </label>
        </div>
        <div class="control-row">
            <div class="control-label">PUMP CONTROL</div>
            <label class="switch">
                <input type="checkbox" id="pump_switch" onchange="setPump()">
                <span class="slider"></span>
            </label>
        </div>
    </div>
</div>
<div class="footer">Uptime: <span id="uptime">0</span> sec</div>
<script>
function formatUptime(seconds){
    seconds = Number(seconds);
    const days = Math.floor(seconds / 86400);
    seconds %= 86400;
    const hours = Math.floor(seconds / 3600);
    seconds %= 3600;
    const minutes = Math.floor(seconds / 60);
    seconds %= 60;
    return `${days}d ${hours}h ${minutes}m ${seconds}s`;
}
async function setMode(){
    const auto = document.getElementById('auto_mode').checked ? 1 : 0;
    await fetch(`/setMode?auto=${auto}`);
    updateData();
}
async function setPump(){
    const state = document.getElementById('pump_switch').checked ? 1 : 0;
    await fetch(`/setPump?state=${state}`);
    updateData();
}
async function updateData(){
    try{
        const response = await fetch('/data');
        const data = await response.json();
        document.getElementById('temp').innerText = data.temperature;
        document.getElementById('soil_temp').innerText = data.soil_temperature;
        document.getElementById('soil_moisture').innerText = data.soil_moisture;
        document.getElementById('humidity').innerText = data.humidity;
        document.getElementById('uptime').innerText = formatUptime(Number(data.uptime));
        
        const autoMode = Boolean(Number(data.auto_mode));
        const autoSwitch = document.getElementById('auto_mode');
        autoSwitch.checked = autoMode;
        
        const pumpSwitch = document.getElementById('pump_switch');
        pumpSwitch.checked = Boolean(Number(data.pump_state));
        pumpSwitch.disabled = autoMode;
    }catch(e){
        console.log(e);
    }
}
setInterval(updateData, 2000);
updateData();
</script>
</body>
</html>
)rawliteral";

//Route Web Server
inline void handleRoot() {
    server.sendHeader("Cache-Control", "no-store");
    server.send(200, "text/html", HTML_INDEX);
}

inline void handleData() {
    String json = "{";
    json += "\"temperature\":\"" + (isnan(temperature) ? "NaN" : String(temperature, 1)) + "\",";
    json += "\"soil_temperature\":\"" + String(soil_temperature, 1) + "\",";
    json += "\"soil_moisture\":\"" + String(soil_moisture, 1) + "\",";
    json += "\"humidity\":\"" + (isnan(humidity) ? "NaN" : String(humidity, 1)) + "\",";
    json += "\"uptime\":" + String(millis() / 1000) + ",";
    json += "\"auto_mode\":" + String(auto_mode) + ",";
    json += "\"pump_state\":" + String(pump_state);
    json += "}";
    server.send(200, "application/json", json);
}

inline void handleSetMode() {
    if (server.hasArg("auto")) {
        bool newMode = server.arg("auto").toInt();
        if (auto_mode && !newMode) {
            manual_pump_cmd = pump_state;
        }
        auto_mode = newMode;
    }
    server.send(200, "text/plain", "OK");
}

inline void handleSetPump() {
    if (!auto_mode && server.hasArg("state")) {
        manual_pump_cmd = server.arg("state").toInt();
    }
    server.send(200, "text/plain", "OK");
}

inline void setupWebServer() {
    server.on("/", handleRoot);
    server.on("/data", handleData);
    server.on("/setMode", handleSetMode);
    server.on("/setPump", handleSetPump);
    server.begin();
}

inline void setupWiFi() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);

    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_profont17_tr);
    u8g2.drawStr(6, 29, "CONNECTING TO");
    u8g2.drawStr(33, 45, "WiFi...");
    u8g2.drawLine(0, 31, 127, 31);
    u8g2.sendBuffer();

    Serial.print("Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nConnected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_profont17_tr);
    u8g2.drawStr(24, 20, "CONNECTED");
    u8g2.drawLine(0, 24, 127, 24);
    u8g2.drawStr(3, 40, "IP ADDRESS:");
    u8g2.drawStr(3, 55, WiFi.localIP().toString().c_str());
    u8g2.sendBuffer();

    delay(2000);
}