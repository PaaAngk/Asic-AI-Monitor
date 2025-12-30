#pragma once
#include <vector>
#include "IMinerDriver.h"
#include "AntminerDriver.h"
// #include "IceRiverDriver.h" // Добавить позже

class MinerManager {
private:
    std::vector<MinerSnapshot> _snapshots;
    std::vector<IMinerDriver*> _drivers;
    
    uint32_t _pollInterval = 10000; // 10 сек
    uint8_t _maxParallel = 2;       // Лимит для C3
    
    size_t _currentIndex = 0;

public:
    void init();
    void addMiner(const char* ip, MinerType type);
    void tick(); // Вызывать в loop()
    
    // Доступ для Web API
    const std::vector<MinerSnapshot>& getSnapshots() const { return _snapshots; }
};