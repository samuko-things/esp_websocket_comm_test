#ifndef WEBSOCKET_COMM_H
#define WEBSOCKET_COMM_H

#include <WebSocketsServer.h>
#include "command_functions.h"

String dataMsg = "", dataMsgBuffer, dataMsgBufferArray[3];
String sendMsg = "";

WebSocketsServer webSocketServer = WebSocketsServer(81); // the websocket uses port 81 (standard port for websockets )


void webSocketEvent(byte clientNum, WStype_t type, uint8_t *payload, size_t length)
{
  int indexPos = 0, i = 0;
  switch (type)
  {
  case WStype_DISCONNECTED:
    Serial.println("Client " + String(clientNum) + " disconnected");
    break;

  case WStype_CONNECTED:
    Serial.println("Client " + String(clientNum) + " connected");
    break;

  case WStype_TEXT:
    dataMsg = String((char *)payload);
    Serial.println(dataMsg);

    if (dataMsg != "")
    {
      do
      {
        indexPos = dataMsg.indexOf(',');
        if (indexPos != -1)
        {
          dataMsgBuffer = dataMsg.substring(0, indexPos);
          dataMsg = dataMsg.substring(indexPos + 1, dataMsg.length());
          dataMsgBufferArray[i] = dataMsgBuffer;
          dataMsgBuffer = "";
        }
        else
        {
          if (dataMsg.length() > 0)
            dataMsgBufferArray[i] = dataMsg;
        }
        i += 1;
      } while (indexPos >= 0);
    }

    Serial.println(dataMsgBufferArray[0]);
    Serial.println(dataMsgBufferArray[1]);

    if (dataMsgBufferArray[0] != "")
    {
      digitalWrite(LED_BUILTIN, HIGH);

      if (dataMsgBufferArray[0] == "/led")
      {
        sendMsg = commandLed(dataMsgBufferArray[1].toInt());
        webSocketServer.sendTXT(clientNum, sendMsg);
      }

      else if (dataMsgBufferArray[0] == "/sensor")
      {
        sendMsg = readSensorData(dataMsgBufferArray[0]);
        webSocketServer.sendTXT(clientNum, sendMsg);
      }

      digitalWrite(LED_BUILTIN, LOW);
    }
    else
    {
      digitalWrite(LED_BUILTIN, HIGH);

      sendMsg = "0";
      webSocketServer.sendTXT(clientNum, sendMsg);

      digitalWrite(LED_BUILTIN, LOW);
    }

    sendMsg = "";
    dataMsg = "";
    dataMsgBuffer = "";
    dataMsgBufferArray[0] = "";
    dataMsgBufferArray[1] = "";
    dataMsgBufferArray[2] = "";
    break;

  // For everything else: do nothing
  // case WStype_BIN:
  // case WStype_ERROR:
  // case WStype_FRAGMENT_TEXT_START:
  // case WStype_FRAGMENT_BIN_START:
  // case WStype_FRAGMENT:
  // case WStype_FRAGMENT_FIN:

  default:
    break;
  }
}

#endif