#include <Arduino.h>
#include <algorithm>
#include <functional>
#include <ESPAsyncWebServer.h>

#include "defines.h"
#include "interactive-anims.h"
#include "noninteractive-anims.h"

AsyncWebServer server(80);

void (* volatile ANIMATION)() = nullptr;

void transition(void (*animation)());

void IRAM_ATTR layerSwitch() {
  pinMode(layerPins[layer], INPUT);

  layer++;
  if(layer > 3) {
    layer = 0;
  }

  pinMode(layerPins[layer], OUTPUT);
}

void setup() {
  // Init Layers
  for (int i = 0; i < numLayers; i++) {
    pinMode(layerPins[i], OUTPUT);
    digitalWrite(layerPins[i], LOW);
  }

  hw_timer_t *layerSwitchTimer = timerBegin(1000000);
  timerAttachInterrupt(layerSwitchTimer, &layerSwitch);
  timerAlarm(layerSwitchTimer, 2500, true, 0);

  WiFi.softAP("F4Cube", "bomboclat");

  Serial.println(WiFi.softAPIP());

  server.on("/flow", HTTP_GET, [](AsyncWebServerRequest *req) {
    transition(waveAnimation);
    req->send(200, "text/plain", "ok");
  });

  server.on("/breathe", HTTP_GET, [](AsyncWebServerRequest *req) {
    transition(breatheAnimation);
    req->send(200, "text/plain", "ok");
  });

  server.on("/rain", HTTP_GET, [](AsyncWebServerRequest *req) {
    transition(rainAnimation);
    req->send(200, "text/plain", "ok");
  });

  server.on("/towerlight", HTTP_GET, [](AsyncWebServerRequest *req) {
    transition(sphereAnimation);
    req->send(200, "text/plain", "ok");
  });

  server.on("/volume", HTTP_GET, [](AsyncWebServerRequest *req) {
    transition(volumeAnimation);
    req->send(200, "text/plain", "ok");
  });

  server.on("/movement", HTTP_GET, [](AsyncWebServerRequest *req) {
    transition(movementAnimation);
    req->send(200, "text/plain", "ok");
  });


  server.begin();

  xTaskCreatePinnedToCore(
    udpListenerTask,
    "UDPListener",
    4096,
    NULL,
    2,
    NULL,
    0
  );

  delay(2000);

  // Init Columns
  for (int i = 0; i < numCols; i++) {
    pinMode(colPins[i], OUTPUT);
    digitalWrite(colPins[i], LOW);
  }
}

void transition(void (*animation)()) {
  for(int i = 0; i < numLayers; i++) {
    digitalWrite(layerPins[i], LOW);
    for(int j = 0; j < numCols; j++) {
      digitalWrite(colPins[j], LOW);
    }
  }

  delay(200);
  ANIMATION = animation;
}

void loop() {
  if(ANIMATION != NULL) {
    ANIMATION();
  }
}