#pragma once
#include <ArduinoJson.h>
#include <LittleFS.h>
#include "../../include/AppConfig.h"
#include "../../include/MinerModels.h" // Для MinerType

// Forward declaration, чтобы не тянуть зависимость
class MinerManager; 

class ConfigManager {
private:
    const char* _filename = "/config.json";

public:
    void begin();
    bool load(MinerManager* minerMgr); // Загружает конфиг и наполняет MinerManager
    bool save(const JsonVariant& json); // Сохраняет новый конфиг (приходит с Web API)
    
    // Создает дефолтный конфиг, если файла нет
    void createDefault();
};