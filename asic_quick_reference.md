# ASIC Майнеры - Быстрая Справка по Подключению

## Краткая Сравнение

### Socket-Based API (Порт 4028)

#### 1. ANTMINER
```
Порт: 4028 (TCP)
Команда: {"command":"summary"}
Ответ: JSON
```

#### 2. WHATSMINER  
```
Порт: 4028 (TCP)
Команда: {"cmd":"summary"}
Шифрование: AES-256 для write операций
Требует: Token (get_token -> calculate sign -> send)
```

#### 3. AVALON
```
Порт: 4028 (TCP)
Команда: {"command":"summary"}
Ответ: JSON
Примечание: Совместим с CGMiner API
```

### HTTP-Based API (Порт 80/443)

#### 4. INNOSILICON
```
Порт: 80 (HTTP)
Auth: HTTP Basic Auth
Endpoints: /api/getErrorDetail, /api/checkDNS, /api/getFacInfo
⚠️ Старые версии (A10/A11) уязвимы для RCE
```

#### 5. IPOLLO
```
Порт: 80 (HTTP)
Auth: Session-based (root:root by default)
Interface: Web-based configuration
Endpoints: /miner/config, /status, /logs
```

#### 6. ICERIVER
```
Порт: 80/443 (HTTP/HTTPS)
Auth: Token-based (optional)
Endpoints: /api/overview, /api/machine, /api/pools, /api/network
Система прав: view_miner, edit_miner, edit_all, view_all
```

---

## Основные Метрики Для Отслеживания

### Все Майнеры

| Метрика | Socket API | HTTP API | Единица |
|---------|-----------|----------|--------|
| Hashrate (5 min) | GHS/MHS av | rtpow/avgpow | GH/s, MH/s |
| Temperature | Temperature | chiptmp | °C |
| Fan Speed | Fan Speed | fans (array) | RPM |
| Accepted Shares | Accepted | accepted | шт. |
| Rejected Shares | Rejected | rejected | шт. |
| Uptime | Uptime | runtime | сек. |
| Power Consumption | Power | rtpow est. | W |

---

## Примеры Curl Команд

### Antminer
```bash
# Подключиться и получить summary
echo '{"command":"summary"}' | nc -q 1 192.168.1.100 4028

# Получить пулы
echo '{"command":"pools"}' | nc -q 1 192.168.1.100 4028
```

### Whatsminer
```bash
# Получить токен
echo '{"cmd":"get_token"}' | nc -q 1 192.168.1.101 4028

# Получить summary
echo '{"cmd":"summary"}' | nc -q 1 192.168.1.101 4028
```

### IceRiver (HTTP)
```bash
# Получить overview
curl -X GET http://192.168.1.105/api/overview

# Получить пулы
curl -X GET http://192.168.1.105/api/pool/list

# Получить конфигурацию сети
curl -X GET http://192.168.1.105/api/network

# Перезагрузить майнер
curl -X POST http://192.168.1.105/api/machine/reboot
```

### Innosilicon (HTTP)
```bash
# Получить информацию
curl -u admin:admin http://192.168.1.103/api/getErrorDetail

# Проверить DNS
curl -u admin:admin http://192.168.1.103/api/checkDNS

# Получить информацию о фабрике
curl -u admin:admin http://192.168.1.103/api/getFacInfo
```

---

## Типичные Значения JSON Ответов

### Antminer Summary Response
```json
{
  "STATUS": [{"STATUS": "S", "Msg": "Summary"}],
  "SUMMARY": [{
    "MHS av": 84983730.62,
    "Temperature": 80.0,
    "Fan Speed In": 4530,
    "Fan Speed Out": 4530,
    "Power": 3593,
    "Accepted": 804,
    "Rejected": 0,
    "Uptime": 20507
  }]
}
```

### Whatsminer Summary Response
```json
{
  "STATUS": [{"STATUS": "S", "Msg": "Summary"}],
  "SUMMARY": [{
    "MHS av": 84983730.62,
    "Temperature": 80.0,
    "Fan Speed In": 4530,
    "Fan Speed Out": 4530,
    "Chip Temp Min": 75.17,
    "Chip Temp Max": 101.25,
    "Chip Temp Avg": 89.60,
    "Power": 3593,
    "Accepted": 804,
    "Rejected": 0,
    "Uptime": 20507
  }]
}
```

### IceRiver Overview Response
```json
{
  "error": 0,
  "data": {
    "model": "KS0",
    "ip": "10.1.2.2",
    "rtpow": "150G",
    "avgpow": "145G",
    "reject": 0.0,
    "runtime": "00:19:19:27",
    "fans": [1877, 1901, 0, 0],
    "pools": [
      {
        "accepted": 33240,
        "addr": "stratum+tcp://us.kaspa.herominers.com:1207",
        "connect": true,
        "rejected": 7
      }
    ],
    "boards": [
      {
        "no": 1,
        "chiptmp": 67.16,
        "rtpow": "37.68G",
        "state": true
      }
    ]
  }
}
```

---

## Порядок Подключения и Тестирования

### Шаг 1: Проверить Доступность
```bash
# Проверить, доступен ли майнер
ping 192.168.1.100

# Проверить открытый порт (для Socket API)
nc -zv 192.168.1.100 4028

# Проверить открытый порт (для HTTP API)
curl -I http://192.168.1.100
```

### Шаг 2: Получить Базовую Информацию
```bash
# Antminer / Avalon
echo '{"command":"version"}' | nc -q 1 192.168.1.100 4028

# Whatsminer
echo '{"cmd":"get_version"}' | nc -q 1 192.168.1.101 4028

# IceRiver
curl http://192.168.1.105/api/overview | jq '.data | {model, firmver1, softver1}'
```

### Шаг 3: Получить Метрики
```bash
# Antminer
echo '{"command":"summary"}' | nc -q 1 192.168.1.100 4028 | jq '.SUMMARY[0] | {MHS_av, Temperature, Power}'

# IceRiver
curl http://192.168.1.105/api/overview | jq '.data | {rtpow, avgpow, fans, boards}'
```

### Шаг 4: Получить Статус Пулов
```bash
# Antminer
echo '{"command":"pools"}' | nc -q 1 192.168.1.100 4028

# IceRiver
curl http://192.168.1.105/api/pool/list
```

---

## Основные Ошибки и Решения

### Connection Refused
```
Проблема: Connection refused на порту 4028
Решение: 
1. Убедитесь, что майнер включен
2. Проверьте настройку --api-listen в cgminer
3. Попробуйте перезагрузить майнер
```

### Timeout
```
Проблема: Timeout при подключении
Решение:
1. Проверьте сетевую связь (ping)
2. Увеличьте timeout до 30 сек
3. Проверьте настройки firewall
```

### JSON Parse Error
```
Проблема: Ошибка парсинга JSON ответа
Решение:
1. Убедитесь, что ответ полностью получен
2. Проверьте правильность команды
3. Используйте hexdump для отладки
```

### Authentication Failed
```
Проблема: 401 Unauthorized
Решение:
1. Проверьте учетные данные (username/password)
2. Убедитесь, что токен не истек
3. Попробуйте перегенерировать токен
```

---

## Безопасность

### Лучшие Практики

1. **Используйте HTTPS** для HTTP-based API (при возможности)
2. **Ограничьте доступ** через firewall - открывайте только нужные порты
3. **Измените пароли** по умолчанию на iPollo и других майнерах
4. **Не открывайте** API в интернет напрямую
5. **Регулярно обновляйте** прошивки майнеров

### Команды для Тестирования Безопасности

```bash
# Проверить, какие порты открыты
nmap -p 4028,80,443 192.168.1.100

# Проверить, доступен ли API с другой машины
curl --connect-timeout 5 http://192.168.1.100:4028

# Логировать все подключения
tcpdump -i eth0 port 4028 -w capture.pcap
```

---

## Производительность и Оптимизация

### Рекомендуемые Интервалы Опроса

| Тип данных | Интервал | Причина |
|-----------|----------|--------|
| Hashrate | 30 сек - 1 мин | Сглаживание колебаний |
| Temperature | 1-2 мин | Обнаружение проблем |
| Pools Status | 5 мин | Реже меняется |
| Version Info | 1 час | Не меняется часто |
| Accepted Shares | 10-30 сек | Точность учета |

### Оптимизация Bandwith

- Используйте Compression (gzip) для HTTP запросов
- Кэшируйте статичные данные (версия, конфигурация)
- Используйте batch запросы где возможно
- Для Socket API используйте connection pooling

---

## Ссылки на Документацию

1. **Antminer**: https://github.com/bitmaintech/Antminer_firmware
2. **Whatsminer**: https://www.whatsminer.com (официальная документация)
3. **IceRiver**: https://github.com/rdugan/iceriver-oc
4. **Foundry (Antminer альтернатива)**: https://firmware-faq.foundrydigital.com
5. **CGMiner**: http://bitcoinwiki.org/wiki/cgminer

---

## Контрольный Список

### Перед Развертыванием Системы Мониторинга

- [ ] Все майнеры доступны по сети (ping)
- [ ] Открыты необходимые порты (4028, 80, 443)
- [ ] Протестированы подключения к каждому типу майнера
- [ ] Реализована обработка ошибок и таймауты
- [ ] Настроено логирование
- [ ] Реализовано кэширование где необходимо
- [ ] Протестирована работа при перезагрузке майнеров
- [ ] Обновлены все прошивки до последней версии
- [ ] Настроены уведомления об ошибках
- [ ] Проведены нагрузочные тесты

---

**Версия**: 1.0  
**Последнее обновление**: Декабрь 2025  
**Источники**: 65+ источников (см. основной гайд)
