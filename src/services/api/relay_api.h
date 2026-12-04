#pragma once

#include <WebServer.h>

void initRelayAPI(WebServer& server);
void pressRelay(WebServer& server, int relayId);
void updateRelay(WebServer& server, int relayId);