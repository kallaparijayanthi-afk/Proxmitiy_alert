# Proximity Alert (Arduino Uno + HC-SR04)

An ultrasonic sensor measures distance. A red LED lights when an object comes close.

![Wiring diagram](wiring.png)

## Parts
Arduino Uno, HC-SR04 sensor, red LED, 220 ohm resistor, jumper wires.

| From | To |
|---|---|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| D7 | 220 ohm resistor, then LED anode (long leg) |
| LED cathode (short leg) | GND |

## Run in the simulator (Wokwi)
1. Open https://wokwi.com and start a new Arduino Uno project.
2. Replace `sketch.ino` and `diagram.json` with the files in this repo.
3. Press the green play button.
4. Click the sensor and move the distance slider. Watch the LED and the Serial Monitor.

## Run on hardware
Wire as above, open `sketch.ino` in the Arduino IDE (it may ask to put it in a folder named `sketch`), select Arduino Uno and upload. Serial Monitor: 9600 baud.

## Design decisions
- **200 ms read interval:** fast enough to feel instant, and leaves time for old echoes to fade.
- **`millis()` for timing:** the loop is not held up by a long `delay()`.
- **Two thresholds (on below 20 cm, off above 25 cm):** stops the LED flickering near the limit.
- **30 ms echo timeout:** if no echo returns, the LED is off and "No echo" is printed.
