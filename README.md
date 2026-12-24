# Flex-glove robotic hand

A robotic hand that copies the wearer's hand. Flex sensors on a glove measure how far each finger is bent, and an Arduino drives one servo per finger to match. A solo project for ENME351 (Electronics & Instrumentation II) at the University of Maryland: I designed the hand in SolidWorks, built and wired it, and wrote the Arduino and Processing code.

[![Video of the robotic hand following the glove](https://i.ytimg.com/vi/1JtKel0R6Ek/hqdefault.jpg)](https://youtu.be/1JtKel0R6Ek)

**[Watch the demo on YouTube](https://youtu.be/1JtKel0R6Ek)**

## Photos

| Glove open | Glove closed |
|---|---|
| ![Open glove and open robotic hand](docs/glove-open.jpg) | ![Closed glove and curled robotic hand](docs/glove-closed.jpg) |

| OLED readout | Electronics |
|---|---|
| ![OLED showing grip percentage and a bar per finger](docs/oled.jpg) | ![Arduino Uno, breadboard and wiring](docs/wiring.jpg) |

## CAD (SolidWorks)

| Hand assembly | Finger, side view | Finger segment |
|---|---|---|
| ![Hand assembly with servo mounts](docs/cad-assembly.png) | ![Finger curled, side view](docs/cad-finger-side.png) | ![Single finger segment](docs/cad-segment.png) |

## How it works

```
flex sensors (A0-A3) -> Arduino -> 5 servos
                           |-> OLED: state, grip %, a bar per finger
                           |-> red/green LEDs: overall grip
                           '-> USB serial -> Processing live monitor
```

- **Servo control without a library.** `sendAllPulses()` raises all five servo pins together and drops each one when its pulse (1000-2250 µs) is over, once every 20 ms or so.
- **Stop button.** Pressing it stops the servo pulses and turns the LEDs off. Pressing it again resumes.
- **Small display updates.** The OLED redraws one row per loop, so a full refresh doesn't hold up the servos.
- **Grip feedback.** Green is open (20% or less), red is closed (80% or more), and in between the LEDs alternate faster as the grip tightens.
- **Live monitor.** The Processing sketch draws a bar per finger from tab-separated serial data sent about every 50 ms.

## Pins

| Pin | Use |
|---|---|
| A0-A3 | Flex sensors: thumb, index, middle, ring |
| A4, A5 | I2C to a 128x64 SSD1306 OLED at `0x3C` |
| 3, 5, 6, 9, 10 | Servos: thumb, index, middle, ring, pinky |
| 2 | Stop button to GND (internal pull-up) |
| 7, 8 | Red and green LEDs |
| VIN | External power supply |

### Wiring diagram

![Wiring diagram: flex sensors on A0-A3, OLED on A4/A5, servos on D3/D5/D6/D9/D10, stop button on D2, LEDs on D7/D8](docs/wiring-diagram.svg)

Each flex sensor forms a voltage divider with a 10 kΩ resistor. An external supply feeds the Uno's VIN pin, and the servos, sensors and OLED run from the Uno's 5V pin. All grounds are shared.

## Known limit

The pinky copies the ring finger. The OLED uses A4 and A5, which leaves four analog inputs on an Uno. Comments in both sketches mark what to change for a fifth sensor.

## Run it

1. Install the `SSD1306Ascii` library, then upload `arduino/robotic_hand/robotic_hand.ino`. It compiles for an Arduino Uno.
2. Open `processing/hand_monitor/hand_monitor.pde` in Processing and run it. It uses the first serial port listed; change `Serial.list()[0]` if yours is different.
