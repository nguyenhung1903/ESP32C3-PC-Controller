#include "relay_api.h"
#include <ArduinoJson.h>

#include "../../modules/relay/relay.h"
#include "../../modules/led/led.h"
#include "../../configs/esp.h"
#include "../../configs/config.h"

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


void pressRelay(WebServer& server, int relayId) {

    if (relayId != 1) {
        server.send(400, "application/json",
                    R"({"success":false,"message":"Invalid relay ID"})");
        return;
    }

    if (!server.hasArg("plain")) {
        server.send(400, "application/json",
                    R"({"success":false,"message":"Missing request body"})");
        return;
    }

    JsonDocument doc;

    DeserializationError error = deserializeJson(
        doc, server.arg("plain")
    );

    if (error) {
        server.send(400, "application/json",
                    R"({"success":false,"message":"Invalid JSON"})");
        return;
    }

    uint32_t duration = doc["duration"] | 500;

    // Validate duration
    if (duration < 100 || duration > 10000) {
        server.send(400, "application/json",
                    R"({"success":false,"message":"Duration must be between 100 and 10000 ms"})");
        return;
    }

    // blinkLED(2);

    // // Press relay
    // digitalWrite(RELAY1_PIN, RELAY_ON);
    // relay1Held = true;

    // delay(duration);
    // // Release relay
    // digitalWrite(RELAY1_PIN, RELAY_OFF);
    // relay1Held = false;
    relay1Press(duration);

    JsonDocument response;
    response["success"] = true;
    response["data"]["id"] = relayId;
    response["data"]["state"] = "IDLE";
    response["data"]["duration"] = duration;

    String output;
    serializeJson(response, output);

    server.send(200, "application/json", output);
}


void updateRelay(WebServer& server, int relayId) {
    if (!server.hasArg("plain")) {
        server.send(400, "application/json",
                    R"({"success":false,"message":"Missing request body"})");
        return;
    }

    JsonDocument doc;
    DeserializationError error = deserializeJson(
        doc, server.arg("plain")
    );

    if (error || !doc["state"].is<bool>()) {
        server.send(400, "application/json",
                    R"({"success":false,"message":"Invalid JSON or state"})");
        return;
    }

    bool state = doc["state"].as<bool>();

    blinkLED(2);
    if (relayId == 2) {
        // relay2State = state;
        // digitalWrite(RELAY2_PIN, state ? RELAY_ON : RELAY_OFF);
        relay2Set(state);
    } else {
        server.send(400, "application/json",
                    R"({"success":false,"message":"Relay does not support PUT"})");
        return;
    }

    JsonDocument response;
    response["success"] = true;
    response["data"]["id"] = relayId;
    response["data"]["state"] = state;

    String output;
    serializeJson(response, output);

    server.send(200, "application/json", output);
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

    // POST /api/v1/relays/1/press
    server.on("/api/v1/relays/1/press", HTTP_POST, [&server]() {
        pressRelay(server, 1);
    });

    // GET /api/v1/relays/2
    server.on("/api/v1/relays/2", HTTP_GET, [&server]() {
        getRelay(server, 2);
    });

    // PUT /api/v1/relays/2
    server.on("/api/v1/relays/2", HTTP_PUT, [&server]() {
        updateRelay(server, 2);
    });
}