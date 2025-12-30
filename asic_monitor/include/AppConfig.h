#pragma once
#include <Arduino.h>

struct AppConfig {
    // WiFi
    char wifi_ssid[32];
    char wifi_pass[64];
    char hostname[32];

    // System
    uint32_t poll_interval; // сек
    uint32_t tcp_timeout;   // мс
    uint8_t max_parallel;   // лимит сокетов
    
    // Web Auth
    bool auth_enabled;
    char web_login[32];
    char web_pass[32];

    // Конструктор с дефолтными значениями
    AppConfig() {
        strlcpy(wifi_ssid, "RT-GPON-76C0", sizeof(wifi_ssid));
        strlcpy(wifi_pass, "74uUrapEuy", sizeof(wifi_pass));
        strlcpy(hostname, "esp32-miner-mon", sizeof(hostname));
        
        poll_interval = 10;
        tcp_timeout = 3000;
        max_parallel = 2;
        
        auth_enabled = false;
        strlcpy(web_login, "admin", sizeof(web_login));
        strlcpy(web_pass, "admin", sizeof(web_pass));
    }
};

extern AppConfig GlobalConfig; // Объявление глобального экземпляра