#ifndef WEBSOCKET_HANDLER_H
#define WEBSOCKET_HANDLER_H

#include <WebSocketsServer.h>
void initWebSocket(WebSocketsServer& ws);
void handleWebSocketMessage(String msg);

#endif
