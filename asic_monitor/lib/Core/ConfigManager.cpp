#include "ConfigManager.h"
#include "Logger.h"
#include "../Miners/MinerManager.h"

AppConfig GlobalConfig;

void ConfigManager::begin() {
    if (!LittleFS.begin(true)) {
        SysLog.log("FS Mount Failed");
        return;
    }
    // Если файла нет, создадим его, но запишем туда текущие дефолтные значения из AppConfig
    if (!LittleFS.exists(_filename)) {
        SysLog.log("Config not found, creating default");
        createDefault();
    }
}

void ConfigManager::createDefault() {
    File file = LittleFS.open(_filename, "w");
    if (file) {
        // Создаем JSON на основе текущих (хардкодных) значений GlobalConfig
        JsonDocument doc;
        doc["wifi"]["ssid"] = GlobalConfig.wifi_ssid;
        doc["wifi"]["pass"] = GlobalConfig.wifi_pass;
        doc["system"]["poll_interval"] = GlobalConfig.poll_interval;
        
        serializeJson(doc, file);
        file.close();
    }
}

bool ConfigManager::load(MinerManager* minerMgr) {
    File file = LittleFS.open(_filename, "r");
    if (!file) return false;

    JsonDocument doc; 
    DeserializationError error = deserializeJson(doc, file);
    file.close();

    if (error) {
        SysLog.log("Config parse error: %s", error.c_str());
        return false;
    }

    // 1. Парсим системные настройки
    JsonObject wifi = doc["wifi"];
    
    // ВАЖНОЕ ИСПРАВЛЕНИЕ:
    // Перезаписываем настройки только если в JSON что-то есть.
    // Иначе оставляем то, что было в конструкторе AppConfig (хардкод).
    const char* json_ssid = wifi["ssid"] | "";
    const char* json_pass = wifi["pass"] | "";

    if (strlen(json_ssid) > 0) {
        strlcpy(GlobalConfig.wifi_ssid, json_ssid, sizeof(GlobalConfig.wifi_ssid));
        strlcpy(GlobalConfig.wifi_pass, json_pass, sizeof(GlobalConfig.wifi_pass));
    }
    
    JsonObject sys = doc["system"];
    if (sys["poll_interval"]) GlobalConfig.poll_interval = sys["poll_interval"];
    if (sys["tcp_timeout"]) GlobalConfig.tcp_timeout = sys["tcp_timeout"];
    if (sys["max_parallel"]) GlobalConfig.max_parallel = sys["max_parallel"];

    // 2. Наполняем MinerManager
    JsonArray miners = doc["miners"];
    for (JsonObject m : miners) {
        const char* ip = m["ip"];
        int typeInt = m["type"]; 
        bool enabled = m["enabled"] | true;

        if (ip && enabled) {
            minerMgr->addMiner(ip, (MinerType)typeInt);
        }
    }
    
    SysLog.log("Config loaded. SSID: %s", GlobalConfig.wifi_ssid); // Для отладки
    return true;
}

bool ConfigManager::save(const JsonVariant& json) {
    File file = LittleFS.open(_filename, "w");
    if (!file) return false;

    size_t bytes = serializeJson(json, file);
    file.close();
    
    SysLog.log("Config saved: %d bytes", bytes);
    return bytes > 0;
}