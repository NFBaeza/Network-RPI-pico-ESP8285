#include "mqtt.h"

MQTTController::MQTTController(const char* user_id, const char* username, const char* password, int keepalive)
{
    config.user_id = user_id;
    config.username = username;
    config.password = password;

    config.lwt_topic = "leaf/status";
    config.lwt_msg = "disconnected";
    config.keepalive = keepalive;

    char commandUserConfig[250];
    snprintf(commandUserConfig, sizeof(commandUserConfig),
             "AT+MQTTUSERCFG=0,%d,\"%s\",\"%s\",\"%s\",0,0,\"\"", config.scheme, config.user_id,  config.username, config.password);
    
    if(!wifi.sendCommand(commandUserConfig).ok){
        printf(": Error with user configuration\n");
        return;
    } else {
        char commandMqttConfig[250];
        snprintf(commandMqttConfig, sizeof(commandMqttConfig),"AT+MQTTCONNCFG=0,%d,%d,\"%s\",\"%s\",%d,0", config.keepalive, config.disable_clean_session,  config.lwt_topic, config.lwt_msg, config.lwt_qos);
        if(!wifi.sendCommand(commandMqttConfig).ok){
            printf("Error with MQTT configuration\n");
            return;
        }
    };
}


MQTTController::~MQTTController(){
    disconnect();
};

bool MQTTController::connect(const char* brokerIP, const int port, int reconnect){
    if(!wifi.checkWiFiConnection()) return false;

    config.broker = brokerIP;
    config.port = port;
    config.reconnect = reconnect;

    char commandBrokerConfig[250];
    snprintf(commandBrokerConfig, sizeof(commandBrokerConfig),
        "AT+MQTTCONN=0,\"%s\",%d,%d", config.broker, config.port,  config.reconnect);
    
    Response result = wifi.sendCommand(commandBrokerConfig);
    if(!result.ok){
        printf("There is some issues with configuration\n");
        printf("%s", result.data.c_str());
        return false;
    }
    printf("Connection successed\n");
    return true;
}
bool MQTTController::subcriptTopic(const char* topic, int qos){
    char commandSubscript[250];
    snprintf(commandSubscript, sizeof(commandSubscript),
        "AT+MQTTSUB=0,\"%s\",%d", topic, qos);
    Response result = wifi.sendCommand(commandSubscript);
    if(!result.ok){
        printf("There is some issues with subcription\n");
        printf("%s", result.data.c_str());
        return false;
    }
    printf("subscription successed\n");
    return true;
}

void MQTTController::disconnect(){
    char cmd[50] = "AT+MQTTCLEAN=0";
    if(!wifi.sendCommand(cmd).ok){
        printf("There is some issues with disconection\n");
    }
    printf("MQTT Conections has been disconected\n");
}
// bool MQTTController::publish(const char* msg, const char* topic, int qos = 0);
// char* MQTTController::recievefrom(const char* topic, int qos = 0);
