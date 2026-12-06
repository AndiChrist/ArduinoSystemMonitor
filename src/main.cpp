#include <Arduino.h>
#include "DisplayManager.h"
#include "SystemMonitor.h"

DisplayManager displayManager;
SystemMonitor monitor(displayManager);

void setup() {
    Serial.begin(9600);
    monitor.begin();
}

void loop() {
    monitor.update();
}
