#include "WebServerHandler.h"
#include "LittleFS.h"
#include <ArduinoJson.h>
#include "../Core/ConfigManager.h" // Нужно для сохранения конфига
#include "../Core/Logger.h"

// Внешняя ссылка на глобальный конфиг (если нужно читать напрямую)
extern AppConfig GlobalConfig;

WebServerHandler::WebServerHandler(uint16_t port) : _server(port) {}

void WebServerHandler::init(MinerManager* mgr) {
    _minerMgr = mgr;

    // ================= API HANDLERS (Must be first) =================

    // 1. GET /api/miners
    _server.on("/api/miners", HTTP_GET, [this](AsyncWebServerRequest *request) {
        AsyncResponseStream *response = request->beginResponseStream("application/json");
        const auto& snaps = _minerMgr->getSnapshots();
        
        response->print("[");
        for (size_t i = 0; i < snaps.size(); i++) {
            const auto& s = snaps[i];
            if (i > 0) response->print(",");
            
            JsonDocument doc;
            doc["ip"] = s.ip;
            doc["type"] = (int)s.type;
            doc["online"] = (s.status == MinerStatus::WORKING);
            doc["msg"] = s.statusMsg;
            doc["hr_rt"] = s.hashrateRT; 
            doc["uptime"] = (millis() - s.lastSeen) / 1000;
            
            JsonArray fans = doc["fans"].to<JsonArray>();
            for(int f=0; f<s.fanCount; f++) fans.add(s.fans[f]);
            
            JsonArray temps = doc["temps"].to<JsonArray>();
            for(int t=0; t<3; t++) if(s.tempChip[t] > 0) temps.add(s.tempChip[t]);

            serializeJson(doc, *response);
        }
        response->print("]");
        request->send(response);
    });

    // 2. GET /api/system
    _server.on("/api/system", HTTP_GET, [](AsyncWebServerRequest *request) {
        JsonDocument doc;
        doc["heap"] = ESP.getFreeHeap();
        doc["uptime"] = millis() / 1000;
        doc["wifi_rssi"] = WiFi.RSSI();
        
        String response;
        serializeJson(doc, response);
        request->send(200, "application/json", response);
    });

    // 3. GET /api/config (Чтение конфига для UI)
    _server.on("/api/config", HTTP_GET, [](AsyncWebServerRequest *request) {
        // Читаем файл config.json напрямую и отдаем его
        if (LittleFS.exists("/config.json")) {
            request->send(LittleFS, "/config.json", "application/json");
        } else {
            request->send(404, "application/json", "{}");
        }
    });

    // 4. POST /api/config (Сохранение)
    // Используем AsyncCallbackJsonWebHandler для парсинга тела запроса
    AsyncCallbackJsonWebHandler* handler = new AsyncCallbackJsonWebHandler("/api/config", 
        [this](AsyncWebServerRequest *request, JsonVariant &json) {
            
            // Сохраняем JSON в файл через ConfigManager
            // Нам нужен доступ к методу save. 
            // Самый простой способ - создать временный экземпляр или сделать метод статическим.
            // Но лучше использовать глобальный объект ConfigManager, если он есть, 
            // или добавить метод save в AppConfig (но это смешивание логики).
            
            // В данном случае, так как ConfigManager у нас не глобальный (он внутри App),
            // мы можем просто сохранить JSON напрямую в файл здесь.
            
            File file = LittleFS.open("/config.json", "w");
            if (file) {
                serializeJson(json, file);
                file.close();
                SysLog.log("Web: Config saved via API");
                request->send(200, "text/plain", "OK");
            } else {
                request->send(500, "text/plain", "Save Failed");
            }
    });
    _server.addHandler(handler);

    // 5. POST /api/reboot
    _server.on("/api/reboot", HTTP_POST, [](AsyncWebServerRequest *request) {
        request->send(200, "text/plain", "Rebooting...");
        // Отложенная перезагрузка, чтобы успеть отправить ответ
        // В реальном коде лучше использовать флаг в loop(), но здесь хак:
        delay(100); 
        ESP.restart();
    });

    // 6. GET /api/logs (Заглушка, пока нет буфера логов в памяти)
    _server.on("/api/logs", HTTP_GET, [](AsyncWebServerRequest *request) {
        request->send(200, "application/json", "[]");
    });

    // ================= STATIC FILES (Must be last) =================
    
    // Если файл не найден в API, ищем в LittleFS
    _server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
    
    // Обработка 404 для всего остального
    _server.onNotFound([](AsyncWebServerRequest *request) {
        // Если это API запрос, возвращаем JSON ошибку
        if (request->url().startsWith("/api/")) {
            request->send(404, "application/json", "{\"error\":\"Not found\"}");
        } else {
            // Иначе перенаправляем на главную (для SPA роутинга) или 404
            request->send(404, "text/plain", "Not found");
        }
    });
}

void WebServerHandler::begin() {
    _server.begin();
}