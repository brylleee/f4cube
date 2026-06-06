#include <WiFi.h>
#include <WiFiUdp.h>
#include "defines.h"

const int udpPort = 41151;
WiFiUDP udp;
uint8_t params[10];

SemaphoreHandle_t paramsMutex = xSemaphoreCreateMutex();

void udpListenerTask(void *pvParams) {
    udp.begin(udpPort);
    uint8_t local_params[10];

    while(true) {
        int size = udp.parsePacket();
        if(size) {
            int len = udp.read(local_params, sizeof(local_params) - 1);
            if(len > 0) {
                if(xSemaphoreTake(paramsMutex, portMAX_DELAY) == pdTRUE) {
                    memcpy(params, local_params, sizeof(uint8_t) * 10);
                    xSemaphoreGive(paramsMutex);
                }
            }
        }

        vTaskDelay(pdMS_TO_TICKS(1));
    }
}

void volumeAnimation() {
    static uint8_t volume = 0;

    if(volume > 0) volume -= 1;

    if(xSemaphoreTake(paramsMutex, pdMS_TO_TICKS(5)) == pdTRUE) {
        if(params[0] > volume) {
            volume = params[0];
        }
        xSemaphoreGive(paramsMutex);
    }

    digitalWrite(layerPins[0], HIGH);
    digitalWrite(layerPins[1], HIGH);
    digitalWrite(layerPins[2], HIGH);
    digitalWrite(layerPins[3], HIGH);

    for(int i = 0; i < numCols; i++) {
        analogWrite(colPins[i], volume);
    }
}

void movementAnimation() {
    static float cx = 1.5f;
    static float cy = 1.5f;

    if(xSemaphoreTake(paramsMutex, pdMS_TO_TICKS(5)) == pdTRUE) {
        cx = (float)(params[0]) / 63.75f;
        cy = (float)(params[1]) / 63.75f;
        xSemaphoreGive(paramsMutex);
    }

    digitalWrite(layerPins[0], HIGH);
    digitalWrite(layerPins[1], HIGH);
    digitalWrite(layerPins[2], HIGH);
    digitalWrite(layerPins[3], HIGH);

    for(int x = 0; x < 4; x++) {
      for(int y = 0; y < 4; y++) {
        float d = sqrt(
          pow(x - cx, 2) + pow(y - cy, 2)
        );

        int brightness = expf(-(d*d) * 1.2f) * 255.0f;
        analogWrite(colPins[(x * 4) + y], gammaTable[brightness]);
      }
    }

    delay(50);
}