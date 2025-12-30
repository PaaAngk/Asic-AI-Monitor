#pragma once
#include <ESPAsyncWebServer.h>
#include <AsyncJson.h>
#include <ArduinoJson.h>
#include "../Miners/MinerManager.h"

class WebServerHandler {
private:
    AsyncWebServer _server;
    MinerManager* _minerMgr;

public:
    WebServerHandler(uint16_t port);
    void init(MinerManager* mgr);
    void begin();
};