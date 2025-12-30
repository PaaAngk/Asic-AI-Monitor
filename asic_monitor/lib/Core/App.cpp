#include "App.h"
#include "Logger.h"

// Инициализация веб-сервера на порту 80
App::App() : _webServer(80) {}

void App::setup() {
    Serial.begin(115200);
    delay(1000);
    SysLog.log("System Booting...");

    // 1. Загрузка конфига
    _configMgr.begin();
    _minerMgr.init(); // Резервирование памяти
    
    if (!_configMgr.load(&_minerMgr)) {
        SysLog.log("Failed to load config or empty");
    }

    // 2. Сеть
    _netMgr.begin();

    // 3. Веб-сервер
    // Передаем менеджеры, чтобы API мог с ними работать
    _webServer.init(&_minerMgr); 
    _webServer.begin();

    SysLog.log("System Ready");
}

void App::loop() {
    // Неблокирующие вызовы
    _netMgr.handle();
    _minerMgr.tick();
    
    // WebServer асинхронный, handle() не нужен
    
    // Тут можно добавить HealthCheck (RAM monitoring)
    static uint32_t lastHealth = 0;
    if (millis() - lastHealth > 60000) {
        lastHealth = millis();
        if (ESP.getFreeHeap() < 15000) {
            SysLog.log("WARNING: Low Heap: %d", ESP.getFreeHeap());
        }
    }
}