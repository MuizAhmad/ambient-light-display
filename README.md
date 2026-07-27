# Ambient Light Display

An LDR-controlled LED ambient light visualizer built with an Arduino Uno. As the environment gets darker, LEDs activate outward from the center. The central LED uses PWM and linear mapping to gradually brighten before the digital modes take over — my first solo hardware project and introduction to embedded systems.

---

## Demo

[▶ Watch the demo](https://drive.google.com/file/d/1d-Q6xv1oCB3DGOFl1u3_iBZQatMMG10v/view?usp=sharing)

---

## How It Works

A photoresistor (LDR) and a 10kΩ resistor form a voltage divider on A0. As ambient light changes, the voltage at the junction changes — `analogRead()` captures this as a value between 0 and 1023. That value is compared against four thresholds to determine which LED mode is active.

The center LED on pin 6 uses `analogWrite()` with `map()` to produce a smooth 0→255 brightness fade as light approaches the first threshold, rather than snapping on like the others.

| Mode | Light Level | LEDs Active |
|------|-------------|-------------|
| 0 | > 440 | All off — center LED fading in |
| 1 | 281 – 440 | Center 3 — pins 7, 6*, 8 |
| 2 | 161 – 280 | Center 5 — pins 5, 7, 6*, 8, 9 |
| 3 | 121 – 160 | Center 9 — pins 4–10 + 6* |
| 4 | ≤ 120 | All 11 on |

*6\* = PWM center LED*

---

## LED Layout

Position : 1 2 3 4 5 6* 7 8 9 10 11
Pin : 2 3 4 5 7 [6] 8 9 10 11 12
Color : w w w y y y* y y w w w
w = white, y = yellow, y* = PWM center LED

---

## Wiring Diagram

![Wiring Diagram](wiring_diagram.png)

---

## Schematic

![Schematic](schematic.png)

---

## Parts List

| Component | Quantity | Notes |
|-----------|----------|-------|
| Elegoo Uno R3 | 1 | Arduino clone |
| White LED | 6 | Visualization array |
| Yellow LED | 5 | Visualization array + PWM Center LED |
| 220Ω resistor | 11 | One per LED |
| LDR photoresistor | 1 | Connected to A0 |
| 10kΩ resistor | 1 | Voltage divider pull-down |
| Breadboard | 1 | Full size |
| Jumper wires | — | Various |

---

## What I Learned

- How voltage dividers work and why they're used for analog sensing
- Current limiting with resistors — why every LED needs one and how to calculate the value
- PWM output and the difference between `digitalWrite()` and `analogWrite()`
- Non-blocking code structure using `millis()` instead of `delay()`
- How to read Serial Monitor output to verify sensor behaviour before writing control logic
- The difference between open-loop and closed-loop control

---

## Repository Contents

| File | Description |
|------|-------------|
| `ldr_controlled_led.ino` | Fully annotated Arduino sketch |
| `PSEUDOCODE.md` | Plain English logic breakdown |
| `wiring_diagram.png` | Breadboard layout |
| `schematic.png` | Circuit schematic |
| `components.csv` | Components list from circuit diagram |

---

## Reflection

This project helped break the barrier of uncertainty and fear associated with circuitry and microcontrollers. I took the initiative to learn something that no one has ever told me to learn because I felt a passion and a drive to explore the field of electronics. Since I did not cause a single LED to burn out, and I had a lot of fun designing and implementing the circuit on my own, with my creative liberty driving my decisions. As a result, my next project will be more audacious and sophisticated as I would like to delve into the magic of motors and create physical components that attach to these motors to interact with the space around them (I will probably make a robot).

---

## Author

Muiz Ahmad — [Portfolio](https://automatic-dungeon-b68.notion.site/Muiz-Ahmad-2dcb19db5dd8819d9fa6f19f81aecbe2) · [LinkedIn](https://www.linkedin.com/in/muiz-ahmad-a9a38637b/)
