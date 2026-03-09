#include "ESP8285.h"

#define UART_ID      uart0
#define BAUD_RATE    115200
#define UART_TX_PIN  0
#define UART_RX_PIN  1

ESP8285Controller::ESP8285Controller() {
    uart_init(UART_ID, BAUD_RATE);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);
}

ESP8285Controller::~ESP8285Controller() {
    uart_deinit(UART_ID);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_NULL);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_NULL);
}

Response ESP8285Controller::sendCommand(const char* cmd, uint32_t timeout_ms) {
    // Flush any stale data
    while (uart_is_readable(UART_ID)) uart_getc(UART_ID);

    //printf("> %s\n", cmd);
    uart_puts(UART_ID, cmd);
    uart_puts(UART_ID, "\r\n");

    return waitForResponse(timeout_ms);
    
}

Response ESP8285Controller::waitForResponse(uint32_t timeout_ms) {
    char buf[256];
    int  pos = 0;
    Response response;
    absolute_time_t deadline = make_timeout_time_ms(timeout_ms);

    while (!time_reached(deadline)) {
        if (!uart_is_readable_within_us(UART_ID, 10000)) continue;

        char c = uart_getc(UART_ID);
        //putchar(c);

        if (pos < (int)sizeof(buf) - 1) buf[pos++] = c;
        buf[pos] = '\0';

        if (strstr(buf, "OK\r\n") || strstr(buf, "OK\n")){
            response.ok = true;
            response.data = buf;
            return response;
        } 

        if (strstr(buf, "ERROR") || strstr(buf, "FAIL")){
            response.ok = false;
            response.data = buf;
            return response;
        }        
    }
    printf("[timeout]\n");
    response.data = "\n";
    response.ok = false;
    return response;
}


std::string ESP8285Controller::waitForDataMQTT(uint32_t timeout_ms) {
    char buf[512];
    int pos = 0;
    absolute_time_t deadline = make_timeout_time_ms(timeout_ms);

    while (!time_reached(deadline)) {
        if (!uart_is_readable_within_us(UART_ID, 10000)) continue;

        char c = uart_getc(UART_ID);
        if (pos < (int)sizeof(buf) - 1) buf[pos++] = c;
        buf[pos] = '\0';

        if (pos > 0 && buf[pos - 1] == '\n' && strstr(buf, "+MQTTSUBRECV:")) {
            return std::string(buf, pos);
        }
    }
    return "";
}

bool ESP8285Controller::connectWiFi(const char* WIFI_SSID, const char* WIFI_PASSWORD){
    if (!sendCommand("AT").ok) {
        printf("No response from ESP8285. Check wiring.\n");
        return false;
    }

    sendCommand("AT+CWMODE=1");

    char join_cmd[128];
    snprintf(join_cmd, sizeof(join_cmd),
             "AT+CWJAP=\"%s\",\"%s\"", WIFI_SSID, WIFI_PASSWORD);

    Response result = sendCommand(join_cmd, 20000);

    if (!result.ok) {
        printf("WiFi connection failed.\n");
        printf("error: %s\n", result.data.c_str());  // .c_str() converts std::string to const char*
    }

    printf("WiFi connection success.\n");
    return true;
}

std::string ESP8285Controller::getIP(){
    if (!checkWiFiConnection()){
        return "";
    }

    std::string version = "";
    Response res = sendCommand("AT+CIFSR");
    size_t start = res.data.find("\"");
    if (start != std::string::npos) {
        size_t end = res.data.find('\n', start);
        version = res.data.substr(start+1, end - 3 - start);
        printf("Device IP: %s\n", version.c_str());
    } else {
        printf("Device IP not found\n");
    }

    return version;
}

void ESP8285Controller::checkAPAvailable(){
    printf("%s", sendCommand("AT+CWLAP").data.c_str());
}

void ESP8285Controller::checkATVersion(){
    if (!checkWiFiConnection()){
        return;
    }

    Response res = sendCommand("AT+GMR");

    size_t start = res.data.find("AT version:");
    if (start != std::string::npos) {
        size_t end = res.data.find('(', start);
        std::string version = res.data.substr(start, end - start);
        printf("%s\n", version.c_str());
    } else {
        printf("AT version not found\n");
    }
}

bool ESP8285Controller::disconnectWiFi(){
    if (!sendCommand("AT").ok) {
        printf("No response from ESP8285. Check wiring.\n");
        return false;
    }

    if(checkWiFiConnection()){
        Response result = sendCommand("AT+CWQAP");

        if (!result.ok) {
            printf("issue disconnecting Wifi.\n");
            printf("error: %s\n", result.data.c_str());  // .c_str() converts std::string to const char*
        }

        printf("WiFi has been disconected.\n");
        return true;
    }
    return false;
}

bool ESP8285Controller::checkWiFiConnection(){
    if (!sendCommand("AT").ok) {
        printf("No response from ESP8285. Check wiring.\n");
        return false;
    }

    Response res = sendCommand("AT+CWJAP?");
    if(!res.ok){
        printf("Device is not connected to any WiFi\n");
        return res.ok;
    }
    return res.ok;
}