#pragma once
#include "IMinerDriver.h"
#include <WiFiClient.h>
#include <ArduinoJson.h>

class AntminerDriver : public IMinerDriver {
private:
    MinerSnapshot* _data;
    WiFiClient _client;
    
    enum State { IDLE, CONNECTING, SENDING, READING, PARSING, FINISHED, ERROR };
    State _state;
    
    uint32_t _stateTime;
    const uint16_t _port = 4028;
    const uint32_t _timeout = 2000; // 2 сек таймаут
    
    // Буфер для JSON (статический, чтобы не дергать кучу)
    JsonDocument _doc; 

    void setError(const char* msg);
    void parseStats();

public:
    AntminerDriver();
    void init(MinerSnapshot* snapshot) override;
    void startPoll() override;
    void poll() override;
    bool isBusy() override;
    const char* getIp() override;
};