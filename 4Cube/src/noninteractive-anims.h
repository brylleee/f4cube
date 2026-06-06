#include "Arduino.h"
#include "defines.h"

void breatheAnimation() {
  for(int i = 0; i < numLayers; i++) {
    digitalWrite(layerPins[i], HIGH);
  }

  for(int i = 0; i <= 254; i++) {
    for(int j = 0; j < numCols; j++) {
      analogWrite(colPins[j], gammaTable[i]);
    }
    delay(10);
  }

  for(int i = 254; i >= 0; i--) {
    for(int j = 0; j < numCols; j++) {
      analogWrite(colPins[j], gammaTable[i]);
    }
    delay(10);
  }

  delay(500);
}

void waveAnimation() {
    static float t = 0.0f;

    digitalWrite(layerPins[0], HIGH);
    digitalWrite(layerPins[1], HIGH);
    digitalWrite(layerPins[2], HIGH);
    digitalWrite(layerPins[3], HIGH);

    for(int j = 0; j < numCols; j++) {

        int x = j % 4;
        int z = j / 4;

        int brightness = constrain(
            (
                1.0f +
                sinf(
                    t
                    + ((float)x / 4.0f) * TWO_PI
                    - ((float)z / 4.0f) * TWO_PI
                )
            ) * 127.5f,
            0,
            255
        );

        analogWrite(
            colPins[j],
            gammaTable[brightness]
        );
    }

    t += 0.05f;

    delay(10);
}

void sphereAnimation() {
    static float k = 0.0;
    static float multiplier = 0.05;
    static float t = 0;

    float cx = 1.5f + sin(t);
    float cy = 1.5f + cos(t);

    digitalWrite(layerPins[0], HIGH);
    digitalWrite(layerPins[1], HIGH);
    digitalWrite(layerPins[2], HIGH);
    digitalWrite(layerPins[3], HIGH);

    for(int x = 0; x < 4; x++) {
      for(int y = 0; y < 4; y++) {
        float d = sqrt(
          pow(x - cx, 2) + pow(y - cy, 2)
        );

        int brightness = expf(-(d*d) * k) * 255.0f;
        analogWrite(colPins[(x * 4) + y], gammaTable[brightness]);
      }
    }

    delay(50);
    k += multiplier;
    t += 0.05;

    if ( k > 1.2f || k < 0 ) multiplier *= -1;
}

void rainAnimation() {
  static int brightness[numCols] = {0};
  static unsigned long lastUpdate = 0;

  for(int i = 0; i < numLayers; i++) {
    digitalWrite(layerPins[i], HIGH);
  }

  if (millis() - lastUpdate > 50) {
    lastUpdate = millis();

    for (int i = 0; i < numCols; i++) {
      brightness[i] = brightness[i] * 0.75;
      if (brightness[i] < 5) {
        brightness[i] = 0;
      }
    }

    // Spawn new streaks with a random probability
    if (random(75 ) < 15) {
      int col = random(numCols);
      brightness[col] = 255;
    }
  }

  for (int i = 0; i < numCols; i++) {
    analogWrite(colPins[i], gammaTable[brightness[i]]);
  }

  delay(10);
}