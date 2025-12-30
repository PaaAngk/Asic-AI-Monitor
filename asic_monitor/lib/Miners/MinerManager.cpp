#include "MinerManager.h"

void MinerManager::init() {
    // Резервируем память, чтобы вектор не переезжал
    _snapshots.reserve(10);
    _drivers.reserve(10);
}

void MinerManager::addMiner(const char* ip, MinerType type) {
    MinerSnapshot snap;
    strncpy(snap.ip, ip, IP_LEN - 1);
    snap.type = type;
    
    _snapshots.push_back(snap);
    
    // Создаем драйвер и привязываем к только что созданному snapshot
    // Важно: pointers to vector elements might invalidate on resize if not reserved!
    // Поэтому мы используем index или указатель, но аккуратно.
    // Лучше всего передавать указатель при инициализации драйвера.
    
    IMinerDriver* drv = nullptr;
    if (type == MinerType::ANTMINER) {
        drv = new AntminerDriver();
    } 
    // else if ICERIVER...
    
    if (drv) {
        // Привязываем к последнему элементу
        drv->init(&_snapshots.back());
        _drivers.push_back(drv);
    }
}

void MinerManager::tick() {
    // 1. Обслуживание FSM всех драйверов
    int activeCount = 0;
    for (auto drv : _drivers) {
        drv->poll();
        if (drv->isBusy()) {
            activeCount++;
        }
    }

    // 2. Запуск новых задач, если есть слоты
    if (activeCount < _maxParallel && !_drivers.empty()) {
        // Простая Round-Robin логика
        // Ищем кандидата, которого пора опрашивать
        // (В реальном коде тут проверка времени lastSeen + interval)
        
        IMinerDriver* candidate = _drivers[_currentIndex];
        MinerSnapshot* snap = &_snapshots[_currentIndex]; // Получаем доступ к данным через индекс
        
        // Простая логика: если не занят и прошло время
        if (!candidate->isBusy()) {
             uint32_t now = millis();
             // Backoff: если failCount > 3, опрашиваем реже (x3 интервал)
             uint32_t effectiveInterval = _pollInterval;
             if (snap->failCount > 3) effectiveInterval *= 3;

             if (now - snap->lastSeen > effectiveInterval && now - snap->lastSeen > 2000) { // защита от частого опроса
                 candidate->startPoll();
             }
        }

        _currentIndex++;
        if (_currentIndex >= _drivers.size()) _currentIndex = 0;
    }
}