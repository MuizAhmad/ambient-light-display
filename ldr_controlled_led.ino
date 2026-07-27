/**
 * @file    ldr_controlled_led.ino
 * @brief   LDR-controlled LED ambient light display with PWM center LED
 *
 * @description
 *   Reads ambient light level from a photoresistor (LDR) connected to A0
 *   via a voltage divider with a 10kΩ resistor. Maps the light level to
 *   one of five LED modes, turning on an increasing number of LEDs as the
 *   environment gets darker. Acts as a physical data visualizer where the
 *   number of active LEDs represents current light intensity.
 *
 *   The central LED (pin 6, PWM) uses linear mapping to gradually brighten
 *   from 0 to 255 as ambient light drops from maximum brightness toward
 *   the Mode 1 threshold. Once Mode 1 is reached it locks to full brightness
 *   alongside the other LEDs.
 *
 * @hardware
 *   - Elegoo Uno R3 (Arduino Clone)
 *   - 10x visualization LEDs (D2–D5, D7–D12), each with a 220Ω resistor
 *   - 1x PWM center LED (D6), with a 220Ω resistor
 *   - 1x LDR (photoresistor) on A0 with 10kΩ pull-down resistor
 *
 * @wiring
 *   LEDs   : Digital pins D2–D5, D7–D12 → 220Ω resistor → LED anode (+) → LED cathode (-) → GND
 *   Center : Digital pin D6 (PWM) → 220Ω resistor → LED anode (+) → LED cathode (-) → GND
 *   LDR    : 5V → LDR → A0 → 10kΩ resistor → GND
 *
 * @led_layout
 *   Position : 1    2    3    4    5    6*   7    8    9    10   11
 *   Pin      : 2    3    4    5    7   [6]   8    9    10   11   12
 *   Color    : w    w    w    y    y    y*   y    y    w    w    w
 *   (w = white LED, y = yellow LED, y* = PWM mapped center LED)
 *
 * @modes
 *   Mode 0 : lightLevel > 440         | ALL OFF (center LED fades 0→255)
 *   Mode 1 : 280 < lightLevel <= 440  | pins 7, 6*, 8        (3 LEDs)
 *   Mode 2 : 160 < lightLevel <= 280  | pins 5, 7, 6*, 8, 9  (5 LEDs)
 *   Mode 3 : 120 < lightLevel <= 160  | pins 4–10            (9 LEDs + 6*)
 *   Mode 4 : lightLevel <= 120        | ALL ON — pins 2–12
 *
 * @author  Muiz Ahmad
 * @date    July 11th 2026
 */
// ── Pin configuration ────────────────────────────────────────────────────────
// 10 visualization LEDs — pin 6 is excluded (CENTER_PIN, handled separately)
// colour:  w    w    w    y    y    y    y    w    w    w
// index:   0    1    2    3    4    5    6    7    8    9
// pin:     2    3    4    5    7    8    9    10   11   12

int ledPins[] = {2, 3, 4, 5, 7, 8, 9, 10, 11, 12};
const int CENTER_PIN = 6;
const int LDR_PIN = A0;
const int LED_COUNT = 10;

// ── Thresholds ───────────────────────────────────────────────────────────────
const int THRESHOLD_1 = 440;
const int THRESHOLD_2 = 280;
const int THRESHOLD_3 = 160;
const int THRESHOLD_4 = 120;

// ── Brightness mapping bounds ─────────────────────────────────────────────────
// MAX_LIGHT is the brightest analogRead value observed in your environment.
// Calibrate by opening Serial Monitor in a fully lit room and noting the peak value.
const int MAX_LIGHT = 960;

// ── Serial timing ─────────────────────────────────────────────────────────────
unsigned long lastSerialTime = 0;
const unsigned long SERIAL_INTERVAL = 200; // print every 200ms

// ─────────────────────────────────────────────────────────────────────────────
void setup() {
  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(ledPins[i], OUTPUT);
  }
  pinMode(CENTER_PIN, OUTPUT);
  Serial.begin(9600);
  Serial.println("lightLevel,centerBrightness");
}

// ─────────────────────────────────────────────────────────────────────────────
void loop() {
  unsigned long now = millis();
  int lightLevel = analogRead(LDR_PIN);

  // ── Center LED brightness mapping ─────────────────────────────────────────
  // In Mode 0 the center LED linearly brightens from 0→255 as light drops
  // toward THRESHOLD_1. In Mode 1 and beyond it locks at full brightness.
  int centerBrightness;
  if (lightLevel > THRESHOLD_1) {
    centerBrightness = map(lightLevel, MAX_LIGHT, THRESHOLD_1, 0, 255);
    centerBrightness = constrain(centerBrightness, 0, 255);
  } else {
    centerBrightness = 255;
  }
  analogWrite(CENTER_PIN, centerBrightness);

  // ── Visualization modes ───────────────────────────────────────────────────

  // Mode 1: pins 7, 6*, 8 ON — center 3 yellow LEDs
  if (lightLevel <= THRESHOLD_1 && lightLevel > THRESHOLD_2) {
    for (int i = 0; i < LED_COUNT; i++) digitalWrite(ledPins[i], LOW);
    digitalWrite(ledPins[4], HIGH); // pin 7 — yellow
    digitalWrite(ledPins[5], HIGH); // pin 8 — yellow

  // Mode 2: pins 5, 7, 6*, 8, 9 ON — all 5 yellow LEDs
  } else if (lightLevel <= THRESHOLD_2 && lightLevel > THRESHOLD_3) {
    for (int i = 0; i < LED_COUNT; i++) digitalWrite(ledPins[i], LOW);
    digitalWrite(ledPins[3], HIGH); // pin 5  — yellow
    digitalWrite(ledPins[4], HIGH); // pin 7  — yellow
    digitalWrite(ledPins[5], HIGH); // pin 8  — yellow
    digitalWrite(ledPins[6], HIGH); // pin 9  — yellow

  // Mode 3: pins 4–10 ON — all yellows + 2 whites either side
  } else if (lightLevel <= THRESHOLD_3 && lightLevel > THRESHOLD_4) {
    for (int i = 0; i < LED_COUNT; i++) digitalWrite(ledPins[i], LOW);
    for (int i = 2; i < 8; i++) digitalWrite(ledPins[i], HIGH);

  // Mode 4: ALL ON — all 11 LEDs including center
  } else if (lightLevel <= THRESHOLD_4) {
    for (int i = 0; i < LED_COUNT; i++) digitalWrite(ledPins[i], HIGH);

  // Mode 0: ALL OFF — only center LED active, fading in above
  } else {
    for (int i = 0; i < LED_COUNT; i++) digitalWrite(ledPins[i], LOW);
  }

  // ── Serial plotter — prints every 200ms to keep output readable ───────────
  if (now - lastSerialTime >= SERIAL_INTERVAL) {
    lastSerialTime = now;
    Serial.print(lightLevel);
    Serial.print(",");
    Serial.println(centerBrightness);
  }
}