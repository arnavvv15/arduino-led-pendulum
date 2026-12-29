# Arduino LED Pendulum with Buzzer

Light swings back and forth across four LEDs like a pendulum, with a beep on every beat. Built on a breadboard with an Arduino UNO.

![Four LEDs flashing in turn on a breadboard](images/demo.gif)

**Status:** circuit built and working, as shown above. The sketch here is a newer version with non-blocking timing. It passed a timing simulation but has not been run on the board yet.

## At a glance

| | |
|---|---|
| **Board** | Arduino UNO |
| **Outputs** | 4 LEDs on D6 to D9, piezo buzzer on D10 |
| **Tempo** | 120 BPM, set by one constant |
| **Flash and beep** | 100 ms on each beat |
| **Timing** | `millis()`, with no `delay()` calls |
| **Language** | C++ (Arduino) |

## Wiring

![Wiring diagram](images/wiring.svg)

| Part | Arduino pin | Resistor |
|---|---|---|
| LED 1 | D6 | 1 kΩ |
| LED 2 | D7 | 1 kΩ |
| LED 3 | D8 | 1 kΩ |
| LED 4 | D9 | 1 kΩ |
| Buzzer | D10 | 220 Ω |

Each LED's long leg faces the Arduino pin. The other side of every part goes to GND.

## How it works

1. The tempo sets the time between beats. At 120 BPM, that is 60,000 ÷ 120 = 500 ms.
2. On each beat, one LED turns on and the buzzer beeps for 100 ms.
3. The position moves along by one LED. At either end, the direction reverses.

The order is 1, 2, 3, 4, 3, 2, 1 and so on, so one full swing takes six beats, or 3 seconds at 120 BPM.

## Design choices

- **`millis()` instead of `delay()`:** the loop never stops to wait, so a button or knob could be added without missing input.
- **Steady tempo:** each beat is scheduled from the last planned beat, so small delays don't add up over time.
- **Direction as +1 or -1:** one variable moves the light both ways, and the ends only flip its sign.

## Run it

1. Open `arduino-led-pendulum.ino` in the Arduino IDE.
2. Select **Arduino UNO** and the right port, then upload.
3. Change `BPM` at the top of the sketch to set the tempo.

## Files

| Path | What it is |
|---|---|
| `arduino-led-pendulum.ino` | The sketch |
| `images/demo.gif` | The circuit running |
| `images/wiring.svg` | Wiring diagram |

## Next steps

- Run the new sketch on the board and record a clip
- Add a knob to change the tempo while it runs
- Show the BPM on an LCD

## Background

The circuit started as an exercise in the University of Alberta Electrical Engineering Club's hardware certificate. The clip shows that first version.
