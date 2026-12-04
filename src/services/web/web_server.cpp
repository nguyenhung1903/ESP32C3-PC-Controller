#include "web_server.h"

#include <LittleFS.h>
#include <WiFi.h>

#include "../../modules/relay/relay.h"
#include "../../modules/pc_status/pc_status.h"
#include "../blynk/blynk_service.h"
#include "../../configs/config.h"

void initWebServer(WebServer& server) {

    // Dashboard
    server.on("/", [&server]() {
        File file = LittleFS.open("/index.html", "r");

        if (!file) {
            server.send(500, "text/plain", "HTML not found");
            return;
        }

        server.streamFile(file, "text/html");
        file.close();
    });

    // PC status
    server.on("/pcstatus", [&server]() {
        PCStatus status = getPCStatus(val);

        String json = "{";
        json += "\"raw\":" + String(val) + ",";
        json += "\"status\":\"" + getPCStatusLabel(status) + "\"";
        json += "}";

        server.send(200, "application/json", json);
    });

    // Relay 1 - Power button
    server.on("/relay1/press", [&server]() {
        unsigned long holdMs = RELAY1_DEFAULT_HOLD_MS;

        if (server.hasArg("ms")) {
            unsigned long requested = server.arg("ms").toInt();

            if (requested > 0) {
                holdMs = requested;
            }
        }

        relay1Press(holdMs);

        String json = "{";
        json += "\"pressed\":true,";
        json += "\"hold_ms\":" + String(holdMs);
        json += "}";

        server.send(200, "application/json", json);
    });

    // Relay 2 - Toggle
    server.on("/relay2/toggle", [&server]() {
        relay2Toggle();

        syncRelay2ToBlynk();

        String json = "{";
        json += "\"state\":";
        json += relay2State ? "true" : "false";
        json += "}";

        server.send(200, "application/json", json);
    });

    // CSS
    server.on("/css/style.css", [&server]() {
        File file = LittleFS.open("/css/style.css", "r");

        if (!file) {
            server.send(404, "text/plain", "CSS not found");
            return;
        }

        server.streamFile(file, "text/css");
        file.close();
    });

    // JavaScript
    server.on("/js/app.js", [&server]() {
        File file = LittleFS.open("/js/app.js", "r");

        if (!file) {
            server.send(404, "text/plain", "JS not found");
            return;
        }

        server.streamFile(file, "application/javascript");
        file.close();
    });

    // 404
    server.onNotFound([&server]() {
        server.send(404, "text/plain", "404 - Not Found");
    });
}