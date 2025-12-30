#pragma once
#include <Arduino.h>
#include <vector>

// Типы майнеров
enum class MinerType : uint8_t {
    UNKNOWN = 0,
    ANTMINER, // Port 4028
    ICERIVER, // Port 4111
    WHATSMINER
};

// Статусы FSM и состояния
enum class MinerStatus : uint8_t {
    OFFLINE = 0,
    CONNECTING,
    WORKING,
    PARSE_ERROR,
    HIGH_TEMP,
    LOW_HASH
};

// Константы для статических массивов
constexpr size_t IP_LEN = 16;
constexpr size_t MSG_LEN = 32;
constexpr size_t MAX_FANS = 4;
constexpr size_t MAX_BOARDS = 3;

// Единая структура снимка состояния (без String!)
struct MinerSnapshot {
    // Идентификация
    char ip[IP_LEN];
    MinerType type;
    bool enabled;

    // Состояние
    MinerStatus status;
    char statusMsg[MSG_LEN];
    uint32_t lastSeen;      // millis() последнего успеха
    uint32_t pollCount;
    uint32_t failCount;

    // Телеметрия
    uint64_t hashrateRT;    // H/s
    uint64_t hashrateAvg;   // H/s
    
    int8_t tempChip[MAX_BOARDS];
    int8_t tempBoard[MAX_BOARDS];
    
    uint16_t fans[MAX_FANS];
    uint8_t fanCount;

    // Конструктор по умолчанию
    MinerSnapshot() {
        memset(this, 0, sizeof(MinerSnapshot));
        type = MinerType::UNKNOWN;
        status = MinerStatus::OFFLINE;
        enabled = true;
    }
};