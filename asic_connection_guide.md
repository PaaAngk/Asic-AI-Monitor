# ASIC Майнеры - Полный гайд подключения (HTTP/Socket)

## Оглавление
1. [Antminer](#antminer)
2. [Whatsminer](#whatsminer)
3. [Avalon](#avalon)
4. [Innosilicon](#innosilicon)
5. [iPollo](#ipollo)
6. [IceRiver](#iceriver)

---

## ANTMINER

### Основная информация
- **Протокол**: CGMiner RPC API
- **Порт**: 4028 (TCP Socket)
- **Формат данных**: JSON
- **Аутентификация**: Опциональна (зависит от конфигурации)

### Подключение (Python)

```python
import socket
import json

def antminer_request(ip, port=4028, command="summary"):
    """Отправить команду на Antminer и получить ответ"""
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(10)
        sock.connect((ip, port))
        
        # Форматируем запрос
        request = json.dumps({"command": command})
        sock.send(request.encode())
        
        # Получаем ответ
        response = b""
        while True:
            chunk = sock.recv(4096)
            if not chunk:
                break
            response += chunk
        
        sock.close()
        return json.loads(response.decode())
    except Exception as e:
        return {"error": str(e)}

# Примеры использования
ip = "192.168.1.100"

# Получить сводку
summary = antminer_request(ip, command="summary")
print(json.dumps(summary, indent=2))

# Получить информацию о пулах
pools = antminer_request(ip, command="pools")
print(json.dumps(pools, indent=2))

# Получить статистику
stats = antminer_request(ip, command="stats")
print(json.dumps(stats, indent=2))
```

### Основные команды
- `{"command":"summary"}` - Сводка добычи
- `{"command":"pools"}` - Информация о пулах
- `{"command":"stats"}` - Статистика майнера
- `{"command":"version"}` - Версия API и ПО
- `{"command":"devs"}` - Информация об устройствах
- `{"command":"config"}` - Конфигурация майнера

---

## WHATSMINER

### Основная информация
- **Протокол**: Whatsminer API V2.0.3
- **Порт**: 4028 (TCP Socket)
- **Формат**: JSON с AES-256 шифрованием (для команд записи)
- **Аутентификация**: Требуется токен
- **Таймаут**: 10 секунд

### Подключение (Python)

```python
import socket
import json
import hashlib
import base64
from Crypto.Cipher import AES
from Crypto.Util.Padding import pad

def whatsminer_get_token(ip, port=4028):
    """Получить токен для аутентификации"""
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.settimeout(10)
    sock.connect((ip, port))
    
    # Запрашиваем токен в открытом виде
    request = json.dumps({"cmd": "get_token"})
    sock.send(request.encode())
    
    response = sock.recv(4096).decode()
    sock.close()
    
    return json.loads(response)

def whatsminer_request(ip, cmd, password="admin", port=4028, plaintext=True):
    """Отправить команду на Whatsminer"""
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.settimeout(10)
    sock.connect((ip, port))
    
    # Для команд чтения (plaintext)
    if plaintext:
        request = json.dumps({"cmd": cmd})
    else:
        # Для команд записи требуется шифрование
        token_data = whatsminer_get_token(ip, port)
        # Реализация шифрования AES-256 (см. документацию Whatsminer)
        request = json.dumps({"cmd": cmd})
    
    sock.send(request.encode())
    response = sock.recv(4096).decode()
    sock.close()
    
    return json.loads(response)

# Примеры использования
ip = "192.168.1.101"

# Получить сводку
summary = whatsminer_request(ip, "summary")
print(json.dumps(summary, indent=2))

# Получить пулы
pools = whatsminer_request(ip, "pools")
print(json.dumps(pools, indent=2))

# Получить информацию об устройствах
edevs = whatsminer_request(ip, "edevs")
print(json.dumps(edevs, indent=2))
```

### Основные команды
- `summary` - Сводка с температурой, скоростью вентилятора, мощностью
- `pools` - Список пулов и их статус
- `edevs` - Информация о хеш-бордах
- `status` - Статус btminer
- `get_version` - Версия API и ПО
- `get_miner_info` - Информация о сети

---

## AVALON

### Основная информация
- **Протокол**: CGMiner RPC API
- **Порт**: 4028 (TCP Socket)
- **Формат**: JSON
- **Особенность**: Совместимость с CGMiner форматом

### Подключение (Python)

```python
import socket
import json

def avalon_request(ip, port=4028, command="summary"):
    """Подключиться к Avalon ASIC"""
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(10)
        sock.connect((ip, port))
        
        # Отправляем JSON команду
        request = json.dumps({"command": command})
        sock.send(request.encode())
        
        # Получаем ответ
        response = b""
        while True:
            chunk = sock.recv(4096)
            if not chunk:
                break
            response += chunk
        
        sock.close()
        return json.loads(response.decode())
    except Exception as e:
        return {"error": str(e)}

# Примеры
ip = "192.168.1.102"
summary = avalon_request(ip)
print(json.dumps(summary, indent=2))
```

### Примечание о безопасности
⚠️ Старые версии Avalon (с голубым интерфейсом) имеют уязвимости безопасности. Убедитесь, что используете актуальную версию ПО.

---

## INNOSILICON

### Основная информация
- **Протокол**: HTTP REST API (CGI-style)
- **Порт**: 80 (HTTP)
- **Формат**: JSON
- **Аутентификация**: HTTP Basic Auth
- **URL базис**: `http://<IP>/api/`

### Подключение (Python)

```python
import requests
import json
from requests.auth import HTTPBasicAuth

def innosilicon_request(ip, endpoint, username="admin", password="admin", port=80):
    """Отправить HTTP запрос к Innosilicon API"""
    url = f"http://{ip}:{port}/api/{endpoint}"
    
    try:
        response = requests.get(
            url,
            auth=HTTPBasicAuth(username, password),
            timeout=10
        )
        return response.json()
    except Exception as e:
        return {"error": str(e)}

# Примеры использования
ip = "192.168.1.103"

# Получить информацию о статусе
status = innosilicon_request(ip, "getErrorDetail")
print(json.dumps(status, indent=2))

# Проверить DNS
dns_status = innosilicon_request(ip, "checkDNS")
print(json.dumps(dns_status, indent=2))

# Получить информацию о фабрике
fab_info = innosilicon_request(ip, "getFacInfo")
print(json.dumps(fab_info, indent=2))
```

### Основные endpoint'ы
- `/api/getErrorDetail` - Детали ошибок
- `/api/checkGateWay` - Проверка шлюза
- `/api/checkDNS` - Проверка DNS
- `/api/getFacInfo` - Информация о фабрике
- `/api/type` - Тип майнера (требует токена)

### ⚠️ Проблемы безопасности
- Модели A10/A11 уязвимы для RCE атак
- Обновите ПО до последней версии

---

## IPOLLO

### Основная информация
- **Протокол**: HTTP REST API
- **Порт**: 80 (HTTP)
- **Формат**: JSON
- **Аутентификация**: Session-based
- **Учетные данные по умолчанию**: root:root

### Подключение (Python)

```python
import requests
import json

class iPolloMiner:
    def __init__(self, ip, username="root", password="root"):
        self.ip = ip
        self.base_url = f"http://{ip}"
        self.session = requests.Session()
        self.username = username
        self.password = password
        self.login()
    
    def login(self):
        """Авторизация в web интерфейсе"""
        # Большинство iPollo майнеров используют простую форму входа
        pass  # Зависит от конкретной версии
    
    def get_overview(self):
        """Получить обзор статуса"""
        try:
            response = requests.get(f"{self.base_url}/")
            return response.text
        except Exception as e:
            return {"error": str(e)}
    
    def get_miner_status(self):
        """Получить статус майнера"""
        try:
            # Запрашиваем страницу с информацией
            response = requests.get(f"{self.base_url}/")
            return response.json()
        except Exception as e:
            return {"error": str(e)}
    
    def get_miner_config(self):
        """Получить конфигурацию майнера"""
        try:
            response = requests.get(f"{self.base_url}/")
            return response.json()
        except Exception as e:
            return {"error": str(e)}

# Пример использования
ip = "192.168.1.104"
miner = iPolloMiner(ip)

# Получить статус
status = miner.get_miner_status()
print(json.dumps(status, indent=2))

# Получить конфигурацию
config = miner.get_miner_config()
print(json.dumps(config, indent=2))
```

### Доступные действия
- Просмотр статуса добычи
- Просмотр и изменение пулов
- Изменение сетевых параметров
- Просмотр логов
- Управление питанием

---

## ICERIVER

### Основная информация
- **Протокол**: HTTP REST API
- **Порт**: 80/443 (HTTP/HTTPS)
- **Формат**: JSON с urlencoded параметрами
- **Аутентификация**: Token-based (опционально)
- **Система прав**: view_miner, edit_miner, edit_all, view_all

### Подключение (Python)

```python
import requests
import json
from urllib.parse import urlencode

class IceRiverMiner:
    def __init__(self, ip, port=80, token=None):
        self.ip = ip
        self.port = port
        self.base_url = f"http://{ip}:{port}"
        self.token = token
        self.session = requests.Session()
        if token:
            self.session.headers.update({"Authorization": f"Bearer {token}"})
    
    def get_overview(self):
        """Получить полный обзор (hashrate, пулы, статус бордов)"""
        url = f"{self.base_url}/api/overview"
        try:
            response = self.session.get(url, timeout=10)
            return response.json()
        except Exception as e:
            return {"error": str(e)}
    
    def get_timeseries(self, series_type="hashrate"):
        """Получить временной ряд данных"""
        url = f"{self.base_url}/api/timeseries"
        params = {"series": series_type}
        try:
            response = self.session.get(url, params=params, timeout=10)
            return response.json()
        except Exception as e:
            return {"error": str(e)}
    
    def get_machine_state(self):
        """Получить состояние машины"""
        url = f"{self.base_url}/api/machine"
        try:
            response = self.session.get(url, timeout=10)
            return response.json()
        except Exception as e:
            return {"error": str(e)}
    
    def get_pools(self):
        """Получить список пулов"""
        url = f"{self.base_url}/api/pool/list"
        try:
            response = self.session.get(url, timeout=10)
            return response.json()
        except Exception as e:
            return {"error": str(e)}
    
    def get_network_config(self):
        """Получить конфигурацию сети"""
        url = f"{self.base_url}/api/network"
        try:
            response = self.session.get(url, timeout=10)
            return response.json()
        except Exception as e:
            return {"error": str(e)}
    
    def reboot_miner(self):
        """Перезагрузить майнер"""
        url = f"{self.base_url}/api/machine/reboot"
        try:
            response = self.session.post(url, timeout=10)
            return response.json()
        except Exception as e:
            return {"error": str(e)}
    
    def get_clock_config(self):
        """Получить конфигурацию частоты"""
        url = f"{self.base_url}/api/clock"
        try:
            response = self.session.get(url, timeout=10)
            return response.json()
        except Exception as e:
            return {"error": str(e)}
    
    def update_clock(self, offset):
        """Изменить смещение частоты"""
        url = f"{self.base_url}/api/clock/update"
        params = {"offset": offset}
        try:
            response = self.session.post(url, data=params, timeout=10)
            return response.json()
        except Exception as e:
            return {"error": str(e)}

# Примеры использования
ip = "192.168.1.105"
miner = IceRiverMiner(ip)

# Получить полный обзор
overview = miner.get_overview()
print("Overview:")
print(json.dumps(overview, indent=2))

# Получить список пулов
pools = miner.get_pools()
print("\nPools:")
print(json.dumps(pools, indent=2))

# Получить конфигурацию сети
network = miner.get_network_config()
print("\nNetwork Config:")
print(json.dumps(network, indent=2))

# Получить временной ряд hashrate
timeseries = miner.get_timeseries("hashrate")
print("\nHashrate Timeseries:")
print(json.dumps(timeseries, indent=2))
```

### Основные API endpoints
- `GET /api/overview` - Комбинированные данные
- `GET /api/timeseries?series=<type>` - Временные ряды
- `GET /api/machine` - Состояние машины
- `POST /api/machine/reboot` - Перезагрузка
- `POST /api/machine/shutdown` - Отключение
- `GET /api/pool/list` - Список пулов
- `POST /api/pool/create` - Добавить пул
- `GET /api/clock` - Конфиг частоты
- `POST /api/clock/update` - Изменить частоту
- `GET /api/voltage` - Конфиг напряжения
- `GET /api/fan` - Конфиг вентилятора
- `GET /api/network` - Конфиг сети

---

## Сравнительная таблица

| Параметр | Antminer | Whatsminer | Avalon | Innosilicon | iPollo | IceRiver |
|----------|----------|-----------|--------|-------------|--------|----------|
| **Протокол** | Socket | Socket | Socket | HTTP | HTTP | HTTP |
| **Порт** | 4028 | 4028 | 4028 | 80 | 80 | 80 |
| **Аутентификация** | Опциональна | Токен | Опциональна | Basic Auth | Session | Token |
| **Шифрование** | Нет | AES-256 | Нет | Нет | Нет | Опционально |
| **Таймаут** | 10s | 10s | 10s | - | - | - |
| **Сложность** | Низкая | Средняя | Низкая | Средняя | Средняя | Низкая |

---

## Обработка ошибок и лучшие практики

### Обработка соединений
```python
import socket
import time

def connect_with_retry(ip, port, retries=3, timeout=10):
    """Подключиться с повторными попытками"""
    for attempt in range(retries):
        try:
            sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            sock.settimeout(timeout)
            sock.connect((ip, port))
            return sock
        except socket.timeout:
            print(f"Timeout on attempt {attempt + 1}")
        except ConnectionRefusedError:
            print(f"Connection refused on attempt {attempt + 1}")
        except Exception as e:
            print(f"Error on attempt {attempt + 1}: {e}")
        
        if attempt < retries - 1:
            time.sleep(2 ** attempt)  # Exponential backoff
    
    return None
```

### Валидация IP адреса
```python
import ipaddress

def is_valid_ip(ip):
    """Проверить валидность IP адреса"""
    try:
        ipaddress.ip_address(ip)
        return True
    except ValueError:
        return False
```

### Логирование данных
```python
import logging

logging.basicConfig(level=logging.INFO)
logger = logging.getLogger(__name__)

def log_miner_data(miner_data):
    """Логировать данные майнера"""
    logger.info(f"Hashrate: {miner_data.get('hashrate', 'N/A')}")
    logger.info(f"Temperature: {miner_data.get('temperature', 'N/A')}")
    logger.info(f"Fans: {miner_data.get('fans', 'N/A')}")
```

---

## Заключение

Каждый ASIC майнер имеет свой уникальный API, но они следуют общим принципам:

1. **Socket-based (Antminer, Whatsminer, Avalon)**: Быстро, но требуют парсинга JSON
2. **HTTP-based (Innosilicon, iPollo, IceRiver)**: Более стандартны, легче масштабируются

При разработке систем мониторинга рекомендуется:
- Использовать таймауты соединений
- Реализовать повторные попытки соединения
- Логировать все ошибки и события
- Валидировать входные данные
- Обновлять ПО майнеров до последней версии

---

## Источники

1. Antminer API: https://github.com/bitmaintech/Antminer_firmware
2. Whatsminer API: https://www.whatsminer.com/file/WhatsminerAPI%20V2.0.3.pdf
3. IceRiver API: https://github.com/rdugan/iceriver-oc/blob/main/docs/apidoc.json
4. Foundry Firmware API: https://firmware-faq.foundrydigital.com/api
5. Cryptocurrency ASIC Security Audit: https://jamesachambers.com/cryptocurrency-asic-miners-security-and-hacking-audit/
