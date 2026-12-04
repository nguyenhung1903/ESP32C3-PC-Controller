#include <Arduino.h>
#include <WebServer.h>
#include <LittleFS.h>

#include "src/modules/relay/relay.h"
#include "src/modules/led/led.h"
#include "src/modules/pc_status/pc_status.h"

#include "src/services/wifi/wifi_service.h"
#include "src/services/blynk/blynk_service.h"
#include "src/services/web/web_server.h"

WebServer server(80);

void setup() {
    Serial.begin(115200);

    // Filesystem
    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS initialization failed");
        return;
    }

    File root = LittleFS.open("/");


    // Hardware
    initLED();
    initRelay();

    // WiFi
    initWiFi();
    blinkLED(3);

    // Blynk
    initBlynk();

    // Web Server
    initWebServer(server);
    server.begin();

    Serial.println("Web server started!");
}

void loop() {
    server.handleClient();

    serviceRelay1();
    updatePCStatusValue();

    runBlynk();
}