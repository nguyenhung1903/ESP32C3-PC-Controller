#include "blynk_service.h"

#include "../../configs/blynk.h"
#include "../../configs/config.h"
#include "../../modules/relay/relay.h"
#include "../../modules/pc_status/pc_status.h"
#include "../../services/wifi/wifi_service.h"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>



BlynkTimer blynkTimer;

unsigned long lastBlynkOk = 0;

void initBlynk() {
    Blynk.config(BLYNK_AUTH_TOKEN);

    if (Blynk.connect(3000)) {
        lastBlynkOk = millis();
        Serial.println("[BLYNK] Connected!");
    }

    blynkTimer.setInterval(10000L, checkWiFiConnection);
    blynkTimer.setInterval(10000L, checkBlynkConnection);
    blynkTimer.setInterval(60000L, pushPCStatusToBlynk);
}

void runBlynk() {
    Blynk.run();
    blynkTimer.run();
}

void syncRelay2ToBlynk() {
    if (Blynk.connected()) {
        Blynk.virtualWrite(
            BLYNK_VPIN_FAN_SWITCH,
            relay2State ? 1 : 0
        );
    }
}

BLYNK_WRITE(BLYNK_VPIN_POWER_PRESS) {
    if (param.asInt() == 1) {
        relay1Press(RELAY1_DEFAULT_HOLD_MS);
    }
}

BLYNK_WRITE(BLYNK_VPIN_FORCE_SHUT) {
    if (param.asInt() == 1) {
        relay1Press(5000);
    }
}

BLYNK_WRITE(BLYNK_VPIN_FAN_SWITCH) {
    relay2Set(param.asInt() == 1);
}

BLYNK_CONNECTED() {
    Blynk.virtualWrite(
        BLYNK_VPIN_FAN_SWITCH,
        relay2State ? 1 : 0
    );

    Blynk.syncVirtual(BLYNK_VPIN_FAN_SWITCH);
}

void pushPCStatusToBlynk() {
    if (!Blynk.connected()) return;

    PCStatus status = getPCStatus(val);

    Blynk.virtualWrite(
        BLYNK_VPIN_PC_STATUS,
        getPCStatusLabel(status)
    );
}

void checkBlynkConnection() {
    if (WiFi.status() != WL_CONNECTED) return;

    if (Blynk.connected()) {
        lastBlynkOk = millis();
        return;
    }

    Serial.println("[BLYNK] Reconnecting...");

    if (Blynk.connect(3000)) {
        lastBlynkOk = millis();
        Serial.println("[BLYNK] Reconnected!");
        return;
    }

    if (millis() - lastBlynkOk > 300000UL) {
        Serial.println("[BLYNK] Restarting ESP32...");
        ESP.restart();
    }
}