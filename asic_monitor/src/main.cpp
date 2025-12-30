#include <Arduino.h>
#include "App.h"

App application;

void setup() {
    application.setup();
}

void loop() {
    application.loop();
}