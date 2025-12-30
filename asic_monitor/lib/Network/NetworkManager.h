#pragma once
#include <WiFi.h>

class NetworkManager {
private:
    unsigned long _lastCheck = 0;
    bool _connecting = false;
    uint32_t _connectStartTime = 0;

public:
    void begin();
    void handle(); // Вызывать в loop()
    bool isConnected();
    String getIp();
};