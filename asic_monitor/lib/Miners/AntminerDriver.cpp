#include "AntminerDriver.h"

AntminerDriver::AntminerDriver() : _state(IDLE) {}

void AntminerDriver::init(MinerSnapshot* snapshot) {
    _data = snapshot;
}

const char* AntminerDriver::getIp() {
    return _data->ip;
}

bool AntminerDriver::isBusy() {
    return _state != IDLE;
}

void AntminerDriver::startPoll() {
    if (_state == IDLE) {
        _state = CONNECTING;
        _stateTime = millis();
        _data->pollCount++;
    }
}

void AntminerDriver::setError(const char* msg) {
    _state = IDLE;
    _data->status = MinerStatus::OFFLINE;
    _data->failCount++;
    strncpy(_data->statusMsg, msg, MSG_LEN - 1);
    _client.stop();
}

void AntminerDriver::poll() {
    if (_state == IDLE) return;

    // Общий таймаут операции
    if (millis() - _stateTime > _timeout) {
        setError("Timeout");
        return;
    }

    switch (_state) {
        case CONNECTING:
            // connect() блокирующий, но быстрый в локальной сети. 
            // Для полной асинхронности нужен AsyncTCP, но это усложнит FSM.
            if (_client.connect(_data->ip, _port)) {
                _state = SENDING;
            } else {
                setError("Conn Failed");
            }
            break;

        case SENDING:
            if (_client.connected()) {
                // Команда stats дает больше инфо чем summary
                _client.print("{\"command\": \"stats\", \"parameter\": \"0\"}");
                _state = READING;
            } else {
                setError("Disconn during send");
            }
            break;

        case READING:
            if (_client.available()) {
                _state = PARSING;
            } else if (!_client.connected()) {
                setError("No data");
            }
            break;

        case PARSING:
            {
                // Читаем поток прямо в JSON парсер (Zero-copy mode если возможно)
                _doc.clear();
                DeserializationError error = deserializeJson(_doc, _client);
                
                if (!error) {
                    parseStats();
                    _state = FINISHED;
                    _data->status = MinerStatus::WORKING;
                    _data->lastSeen = millis();
                    _data->failCount = 0;
                    strncpy(_data->statusMsg, "OK", MSG_LEN - 1);
                } else {
                    setError("JSON Error");
                }
                _client.stop();
                _state = IDLE;
            }
            break;
            
        default:
            _state = IDLE;
            break;
    }
}

void AntminerDriver::parseStats() {
    // Пример парсинга (структура зависит от версии CGMiner)
    // Обычно данные лежат в массиве STATS
    JsonArray stats = _doc["STATS"];
    if (stats.size() > 0) {
        JsonObject s = stats[0]; // Берем первую плату/устройство
        
        // Хешрейт (обычно в MH/s или GH/s, приводим к H/s)
        // Тут нужна логика детекции единиц, упрощенно:
        float rate = s["GHS 5s"] | 0.0f; 
        _data->hashrateRT = (uint64_t)(rate * 1000000000ULL); // GH/s -> H/s
        
        float rateAvg = s["GHS av"] | 0.0f;
        _data->hashrateAvg = (uint64_t)(rateAvg * 1000000000ULL);

        // Вентиляторы
        _data->fanCount = 0;
        if (s.containsKey("fan1")) { _data->fans[0] = s["fan1"]; _data->fanCount++; }
        if (s.containsKey("fan2")) { _data->fans[1] = s["fan2"]; _data->fanCount++; }
        if (s.containsKey("fan3")) { _data->fans[2] = s["fan3"]; _data->fanCount++; }
        if (s.containsKey("fan4")) { _data->fans[3] = s["fan4"]; _data->fanCount++; }

        // Температуры
        if (s.containsKey("temp_chip1")) _data->tempChip[0] = s["temp_chip1"];
        if (s.containsKey("temp_pcb1")) _data->tempBoard[0] = s["temp_pcb1"];
    }
}