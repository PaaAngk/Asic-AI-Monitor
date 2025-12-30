#pragma once
#include "../../include/MinerModels.h"

class IMinerDriver {
public:
    virtual ~IMinerDriver() {}
    
    // Инициализация (передача указателя на структуру данных)
    virtual void init(MinerSnapshot* snapshot) = 0;
    
    // Запуск цикла опроса (сброс FSM в начало)
    virtual void startPoll() = 0;
    
    // Тик конечного автомата (вызывается в loop)
    virtual void poll() = 0;
    
    // Занят ли драйвер опросом прямо сейчас
    virtual bool isBusy() = 0;
    
    // Получить IP (из snapshot)
    virtual const char* getIp() = 0;
};