#include "NetworkManager.h"
#include "../../include/AppConfig.h"
#include "../Core/Logger.h"

void NetworkManager::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.setHostname(GlobalConfig.hostname);
    SysLog.log("NetMgr: Init. Target SSID: %s", GlobalConfig.wifi_ssid);
}

bool NetworkManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

String NetworkManager::getIp() {
    return WiFi.localIP().toString();
}

void NetworkManager::handle() {
    // Если SSID пустой (даже после загрузки конфига), выходим
    if (strlen(GlobalConfig.wifi_ssid) == 0) {
        static bool warned = false;
        if (!warned) {
            SysLog.log("NetMgr Error: SSID is empty!");
            warned = true;
        }
        return;
    }

    unsigned long now = millis();

    // Проверка состояния раз в 5 секунд
    if (now - _lastCheck > 5000) {
        _lastCheck = now;

        // Если не подключены и не в процессе подключения
        if (WiFi.status() != WL_CONNECTED && !_connecting) {
            SysLog.log("WiFi Lost. Connecting to %s...", GlobalConfig.wifi_ssid);
            
            WiFi.disconnect();
            WiFi.begin(GlobalConfig.wifi_ssid, GlobalConfig.wifi_pass);
            
            _connecting = true;
            _connectStartTime = now;
        }
    }

    // Логика таймаута подключения
    if (_connecting) {
        if (WiFi.status() == WL_CONNECTED) {
            SysLog.log("WiFi Connected! IP: %s", WiFi.localIP().toString().c_str());
            _connecting = false;
            // Сбрасываем таймер проверки, чтобы не спамить сразу
            _lastCheck = now; 
        } else if (now - _connectStartTime > 15000) {
            SysLog.log("WiFi Connect Timeout");
            _connecting = false; 
            WiFi.disconnect(true);
        }
    }
}