#ifndef SERVIDOR_WEB_H
#define SERVIDOR_WEB_H

#include <WebServer.h>
#include "sensors.h"

void initWebServer();
void handleClientRequests();
int getSelectedLedForPot();

#endif