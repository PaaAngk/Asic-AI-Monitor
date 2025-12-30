#include "Logger.h"
#include <stdarg.h>
#include <Arduino.h>

// 1. Создаем глобальный экземпляр, о котором заявлено в .h файле (extern)
Logger SysLog;

void Logger::log(const char* format, ...) {
    // Если нужно, добавьте проверку уровня логирования здесь
    
    char loc_buf[64];
    char * temp = loc_buf;
    va_list arg;
    va_list copy;
    
    va_start(arg, format);
    va_copy(copy, arg);
    
    // Вычисляем нужную длину
    int len = vsnprintf(temp, sizeof(loc_buf), format, copy);
    va_end(copy);
    
    // Если буфера не хватило, выделяем память (но стараемся избегать этого на C3)
    if (len < 0) {
        va_end(arg);
        return;
    }
    
    if (len >= sizeof(loc_buf)) {
        temp = (char*) malloc(len + 1);
        if (temp == NULL) {
            va_end(arg);
            return;
        }
        vsnprintf(temp, len + 1, format, arg);
    }
    
    va_end(arg);
    
    // Вывод в Serial
    Serial.printf("[%lu] %s\n", millis(), temp);
    
    // TODO: Добавить сохранение в кольцевой буфер в RAM для WebUI
    
    if (temp != loc_buf) {
        free(temp);
    }
}