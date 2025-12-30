#pragma once
#include "ConfigManager.h"
#include "../Network/NetworkManager.h"
#include "../Miners/MinerManager.h"
#include "../Web/WebServerHandler.h"

class App {
private:
    ConfigManager _configMgr;
    NetworkManager _netMgr;
    MinerManager _minerMgr;
    WebServerHandler _webServer;

public:
    App();
    void setup();
    void loop();
};