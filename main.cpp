#include <stdio.h>
#include <string.h>
#include <iostream>
#include <cstring>
#include "pico/stdlib.h"
#include "ESP8285.h"
#include "mqtt.h"


int main() {
    stdio_init_all();
    sleep_ms(2000);
    
    printf("=== ESP8285 WiFi ===\n");

    auto& wifi = ESP8285Controller::instance();

    wifi.checkATVersion();
    wifi.connectWiFi("HUAWEI-4Ncg", "AcVvgU2z");
    wifi.checkWiFiConnection();
    wifi.getIP();
    wifi.checkAPAvailable();

    printf("=== ESP8285 MQTT ===\n");

    MQTTController mqttConection = MQTTController("0","leaf1");

    mqttConection.connect("192.168.1.19", 2001);
    mqttConection.subscription2Topic("sensors/", 0);
    mqttConection.publish2Topic("3.555","sensors/", 0);
    //mqttConection.disconnect();

    while (true) {
        mqttConection.recievefromTopic("sensors/");
    }
}