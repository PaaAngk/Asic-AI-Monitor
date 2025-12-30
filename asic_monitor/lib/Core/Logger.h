#pragma once
#include <Arduino.h>
#include <vector>

struct LogEntry {
    uint32_t timestamp;
    char msg[64]; // Фиксированная длина сообщения
};

class Logger {
private:
    static const size_t MAX_LOGS = 30; // Храним последние 30 записей
    LogEntry _logs[MAX_LOGS];
    size_t _head = 0;
    bool _full = false;

public:
    void log(const char* format, ...);
    
    // Для API: получить логи
    // callback функция, чтобы не копировать массив целиком
    void iterate(std::function<void(const LogEntry&)> callback);
};

extern Logger SysLog;