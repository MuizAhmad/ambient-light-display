# Pseudocode — Ambient Light Display

## Setup
1. Set all 10 visualization LED pins as outputs
2. Set center LED pin (pin 6) as output
3. Start serial communication at 9600 baud

## Main Loop
1. Read current light level from LDR on A0 (value between 0 and 1023)
2. Record current time using millis()

## Center LED Brightness
3. IF the room is bright (lightLevel above 440):
      Map the light level to a brightness value between 0 and 255
      The brighter the room, the dimmer the center LED
      The closer to the threshold, the brighter it gets
      Write that brightness to the center LED using PWM
   ELSE (room is dark enough for Mode 1 or beyond):
      Lock center LED to full brightness (255)

## LED Mode Selection
4. Check which mode the current light level falls into:

   MODE 1 — slightly dim (lightLevel between 281 and 440)
      Turn all visualization LEDs off
      Turn on the two yellow LEDs flanking the center (pins 7 and 8)
      Center LED is already at full brightness from step 3

   MODE 2 — moderately dim (lightLevel between 161 and 280)
      Turn all visualization LEDs off
      Turn on all four outer yellow LEDs (pins 5, 7, 8, 9)
      Center LED remains at full brightness

   MODE 3 — dark (lightLevel between 121 and 160)
      Turn all visualization LEDs off
      Turn on a wider band of LEDs (pins 4 through 10 via array index 2–7)
      Center LED remains at full brightness

   MODE 4 — very dark (lightLevel 120 or below)
      Turn all 10 visualization LEDs on
      Center LED remains at full brightness

   MODE 0 — bright room (lightLevel above 440, no mode matched)
      Turn all visualization LEDs off
      Only the center LED is active, fading in as light drops

## Serial Logging
5. Every 200ms, print the current light level and center LED brightness
   to Serial — used for debugging and Serial Plotter visualization
