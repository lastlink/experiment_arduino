# Arduino Experiments

A collection of Arduino sketches and experiments.

## Projects

### lcd_keypad_shield

Demonstrates use of a 16x2 LCD Keypad Shield with an Arduino Uno (or compatible board).

The sketch displays three values — speed (uptime in seconds), voltage, and temperature — on the LCD. The keypad buttons adjust the displayed values:

| Button | Action |
|--------|--------|
| UP | Increment temperature |
| DOWN | Decrement temperature |
| LEFT | Decrement voltage |
| RIGHT | Increment voltage |
| SELECT | Reset voltage and temperature to defaults |

**Hardware:**
- Arduino Uno (or compatible)
- LCD Keypad Shield (16x2, buttons on A0)

**Library:**
- `LiquidCrystal` (built into Arduino IDE)

**Pin mapping:**
| LCD Pin | Arduino Pin |
|---------|-------------|
| RS | 8 |
| EN | 9 |
| D4 | 4 |
| D5 | 5 |
| D6 | 6 |
| D7 | 7 |
| Buttons | A0 |

## Getting Started

1. Open a `.ino` sketch in the Arduino IDE.
2. Select your board and port under **Tools**.
3. Click **Upload**.
