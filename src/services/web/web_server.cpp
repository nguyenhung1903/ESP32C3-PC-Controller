
#include "web_server.h"

#include <ArduinoJson.h>
#include <LittleFS.h>
#include <WiFi.h>

#include "../../modules/relay/relay.h"
#include "../../modules/pc_status/pc_status.h"
#include "../blynk/blynk_service.h"
#include "../api/relay_api.h"

static void sendFile(
    WebServer& server,
    const char* path,
    const char* contentType
) {
    File file = LittleFS.open(path, "r");

    if (!file || file.isDirectory()) {
        server.send(404, "text/plain", "File not found");
        return;
    }

    server.streamFile(file, contentType);
    file.close();
}

static void handleDashboard(WebServer& server) {
    sendFile(server, "/index.html", "text/html");
}

static void handleSystemStatus(WebServer& server) {
    JsonDocument doc;

    PCStatus status = getPCStatus(val);

    doc["success"] = true;

    JsonObject data = doc["data"].to<JsonObject>();

    // Relay status
    data["relays"]["1"]["state"] =
        relay1Held ? "PRESSED" : "IDLE";

    data["relays"]["1"]["held"] = relay1Held;

    data["relays"]["2"]["state"] =
        relay2State ? "ON" : "OFF";

    // PC status
    data["pc"]["raw_value"] = val;
    data["pc"]["status"] = getPCStatusLabel(status);

    // Device status
    data["device"]["uptime"] = millis();
    data["device"]["wifi"]["connected"] = WiFi.status() == WL_CONNECTED;

    data["device"]["wifi"]["ip"] = WiFi.status() == WL_CONNECTED ? WiFi.localIP().toString() : "";

    String response;
    serializeJson(doc, response);

    server.send(200, "application/json", response);
}

static void handlePCStatus(WebServer& server) {
    JsonDocument doc;

    PCStatus status = getPCStatus(val);

    doc["success"] = true;

    JsonObject data = doc["data"].to<JsonObject>();

    data["raw_value"] = val;
    data["status"] = getPCStatusLabel(status);

    String response;
    serializeJson(doc, response);

    server.send(200, "application/json", response);
}

void initWebServer(WebServer& server) {

    // Dashboard
    server.on("/", [&server]() {
        handleDashboard(server);
    });

    // API: System status
    server.on("/api/v1/status", HTTP_GET, [&server]() {
        handleSystemStatus(server);
    });

    // API: PC status
    server.on("/api/v1/pc/status", HTTP_GET, [&server]() {
        handlePCStatus(server);
    });

    // API: Relays
    initRelayAPI(server);

    // Static files
    server.on("/css/style.css", [&server]() {
        sendFile(server, "/css/style.css", "text/css");
    });

    server.on("/js/app.js", [&server]() {
        sendFile(
            server,
            "/js/app.js",
            "application/javascript"
        );
    });

    // 404
    server.onNotFound([&server]() {
        server.send(404, "application/json",
            R"({"success":false,"error":{"code":404,"message":"Not Found"}})"
        );
    });
}
