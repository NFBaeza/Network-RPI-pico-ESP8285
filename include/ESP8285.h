#pragma once

#include <stdio.h>
#include <string.h>
#include <string>
#include "pico/stdlib.h"
#include "hardware/uart.h"
#include "hardware/gpio.h"

struct Response
{
    bool ok;
    std::string data;
};

class ESP8285Controller {
public:
    static ESP8285Controller& instance() {
        static ESP8285Controller inst;
        return inst;
    }

    ESP8285Controller(const ESP8285Controller&) = delete;
    ESP8285Controller& operator=(const ESP8285Controller&) = delete;

    Response sendCommand(const char* cmd, uint32_t timeout_ms = 10000);
    std::string waitForDataMQTT(uint32_t timeout_ms = 10000);
    
    bool connectWiFi(const char* WIFI_SSID, const char* WIFI_PASSWORD);
    std::string getIP();
    void checkATVersion();
    void checkAPAvailable();
    bool disconnectWiFi();
    bool checkWiFiConnection();

private:
    ESP8285Controller();
    ~ESP8285Controller();

    Response waitForResponse(uint32_t timeout_ms);
};