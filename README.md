# F4Cube
Procedurally-generated 4x4x4 LED Cube Animations using ESP32 with Mobile App Integration

![4x4x4](media/4x4x4.png)

---

# Usage
Plug the ESP32 via its Micro USB port to power. The ESP32 will broadcast an AP with the credentials: `F4Cube:bomboclat`.

After successful connection, open the mobile app and simply tap any animations to reflect to the 4x4x4 Cube.

Available Animations:
1. **Flow** - a diagonal sine wave animation
2. **Breathe** - dynamic breathing animation
3. **Rain** - vertical streaks of light at random intervals
4. **Towerlight** - simulates a towerlight using sine, cosine and inverse square law formulas and functions

5. **Volume** - adjusts brightness of LED from volume of phone microphone (make sure to allow access)
6. **Movement*** - moves a blob of light according to phones X and Y orientation

For more information contact me at my email: `bryllevolaivar@iskolarngbayan.pup.edu.ph`, I'm happy to reply ASAP.

# F4Cube Mobile App

![app](media/app.png)

The app is built using NativeScript.

To run the app, download the attached `.apk` file in the Releases section or build from source:

```bash
cd F4Cube
npm install
ns build android
```

or connect your device via ADB and simply flash a debug version
```bash
cd F4Cube
npm install
ns run android
```

Note: It is necessary that you have installed the required SDK and tools to build the app from source.

# Hardware Parts and Connection
| ESP32 Pin(s) | Connected To | Purpose |
|-------------|-------------|---------|
| GPIO23, 22, 3, 21 | LED Matrix Columns C1–C4 | Column Control |
| GPIO19, 18, 5, 17 | LED Matrix Columns C5–C8 | Column Control |
| GPIO4, 16, 0, 2 | LED Matrix Columns C9–C12 | Column Control |
| GPIO15, 25, 33, 32 | LED Matrix Columns C13–C16 | Column Control |
| GPIO13 | 2N2222A Q1 (Base) | Row 1 Driver |
| GPIO14 | 2N2222A Q2 (Base) | Row 2 Driver |
| GPIO27 | 2N2222A Q3 (Base) | Row 3 Driver |
| GPIO26 | 2N2222A Q4 (Base) | Row 4 Driver |
| GND | Q1–Q4 Emitters | Common Ground |
| Q1–Q4 Collectors | LED Matrix Row Buses | Current Sink |

# Perfboard layout

![perfboard layout](media/4x4x4-layout.png)

The exact layout does not have to be followed. As long as connections remain accurate.

These must be followed strictly:
1. The 4x4x4 LEDs must have a common ground at each layer.
2. The 4x4x4 LEDs must have a common anode for each of the 16 columns.
3. Each collector of all transistors must connect to each of the 4 LED layers
4. Each emitter of all transistors must connect to common ground.

---

Sample video at:

[![Demo Video](https://img.youtube.com/vi/yPqbpPwztCg/maxresdefault.jpg)](https://www.youtube.com/watch?v=yPqbpPwztCg)