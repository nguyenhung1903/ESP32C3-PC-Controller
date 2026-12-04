#include "relay_api.h"
#include <ArduinoJson.h>

#include "../../modules/relay/relay.h"

static void getRelays(WebServer& server) {
    JsonDocument doc;

    doc["success"] = true;

    JsonObject data = doc["data"].to<JsonObject>();

    data["1"]["held"] = relay1Held;
    data["1"]["state"] = relay1Held ? "PRESSED" : "IDLE";

    data["2"]["state"] = relay2State ? "ON" : "OFF";

    String response;
    serializeJson(doc, response);

    server.send(200, "application/json", response);
}

static void getRelay(WebServer& server, uint8_t id) {
    JsonDocument doc;

    doc["success"] = true;

    JsonObject data = doc["data"].to<JsonObject>();

    if (id == 1) {
        data["id"] = 1;
        data["held"] = relay1Held;
        data["state"] = relay1Held ? "PRESSED" : "IDLE";
    } 
    else if (id == 2) {
        data["id"] = 2;
        data["state"] = relay2State ? "ON" : "OFF";
    }

    String response;
    serializeJson(doc, response);

    server.send(200, "application/json", response);
}

void initRelayAPI(WebServer& server) {

    // GET /api/v1/relays
    server.on("/api/v1/relays", HTTP_GET, [&server]() {
        getRelays(server);
    });

    // GET /api/v1/relays/1
    server.on("/api/v1/relays/1", HTTP_GET, [&server]() {
        getRelay(server, 1);
    });

    // GET /api/v1/relays/2
    server.on("/api/v1/relays/2", HTTP_GET, [&server]() {
        getRelay(server, 2);
    });
}