# Arduino Morse Code Decoder

Type Morse code with a single push button and see the decoded letters live on an I2C LCD. A buzzer beeps while the button is pressed.

**▶ Run it in your browser:** https://wokwi.com/projects/477086542768530433

## How it works

1. **Press timing:** each press is timed with `millis()`. A press shorter than 300 ms counts as a dot (`.`), and a longer one as a dash (`-`). A 20 ms software debounce filters out false presses.
2. **Live feedback:** the dots and dashes collected so far appear on the LCD's second row, and the buzzer sounds at 1 kHz for as long as the button is held.
3. **Letter decoding:** after 1.5 s of silence, the collected pattern is translated to a letter (A–Z, and `---.` for a space) and written on the first row. Unknown patterns show `?`.

## Hardware

| Component | Arduino Uno pin |
|---|---|
| Push button (to GND, internal pull-up) | D2 |
| Buzzer | D9 |
| LCD 20x4 / 16x2 with I2C backpack (address 0x27) | SDA → A4, SCL → A5, VCC → 5V, GND → GND |

Library: `LiquidCrystal I2C`

## Files

- `sketch.ino`: Arduino code
- `diagram.json`: Wokwi circuit (parts and wiring)
- `libraries.txt`: libraries used by the simulator

## What I learned

- Measuring durations with `millis()` instead of blocking delays
- Debouncing a mechanical button in software
- Building a small state machine: collect symbols, detect the end of a letter, decode, reset
- Driving an I2C LCD

## Ideas for next steps

- Replace the chain of `if` comparisons with a lookup table or binary tree
- Add digits and punctuation
- Adapt the dot/dash threshold to the user's typing speed
- Port it to an ESP32 and send the decoded text over Wi-Fi

Author: Adem Lourchane, USTHB (Algiers)
