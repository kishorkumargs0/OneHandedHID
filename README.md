# One-Handed Matrix Keyboard

Firmware and hardware design for a 12-button USB keyboard layout designed
for one-handed typing, built on an Arduino Leonardo's native USB HID
support.

## Status

**Designed and written. Not yet built or tested on physical hardware.**

I don't currently have the button/breadboard parts to assemble this, so
right now it's a complete firmware design plus a wiring diagram, not a
verified device. I'm posting it as-is because the design (the layer logic,
matrix scanning, and key layout) is the part I think is actually
interesting, and because the firmware logic has been checked in
simulation (see "What's been verified" below). If you build this, please
open an issue with what worked and what didn't.

## The problem

Standard keyboards assume two functioning hands and the fine motor control
to hit small individual keys repeatedly. That assumption doesn't hold for
everyone, people with limited hand mobility (from injury, stroke, cerebral
palsy, arthritis, amputation, etc.), or anyone who's temporarily down to
one hand. Commercial adaptive keyboards exist but tend to be expensive and
not very customizable to one person's specific range of motion.

## The approach

12 momentary push buttons wired as a 4x3 matrix, read by an Arduino
Leonardo, which presents itself to the computer as a real USB keyboard
(no special drivers needed on the host side). 11 of the buttons type
characters; the 12th is a layer key that switches between 3 character
layers, giving 11 x 3 = 33 mappable outputs from 12 physical buttons,
enough for the full alphabet, space, enter, backspace, tab, and basic
punctuation.

The interesting design problem isn't the wiring, it's the layout: see
[`LAYOUT_DESIGN.md`](LAYOUT_DESIGN.md) for why the letters are arranged by
English letter frequency rather than alphabetically, and why the layer key
*latches* instead of requiring a held key combo.

## What's in this repo

- [`firmware/keyboard_hid.ino`](firmware/keyboard_hid.ino) — the Arduino
  sketch: matrix scanning, debouncing, layer state machine, and HID key
  output via the standard `Keyboard.h` library.
- [`LAYOUT_DESIGN.md`](LAYOUT_DESIGN.md) — the full key layout for all 3
  layers and the reasoning behind the ordering.
- [`diagrams/wiring_diagram.svg`](diagrams/wiring_diagram.svg) — how to
  wire the 4x3 matrix (rows, columns, diodes) to an Arduino Leonardo.

## What's been verified

The matrix-index mapping and layer-toggle state machine were extracted
and run as a standalone simulation (not on hardware) to check for
off-by-one errors and ensure every button maps to exactly one key per
layer with no gaps or collisions. That logic checked out. What's
*unverified* is the physical side: real-world debounce timing, whether
20ms is the right debounce window for actual switches, and whether the
double-tap window feels natural in practice.

## If you want to build this

Parts needed:
- 1x Arduino Leonardo (or Micro / Pro Micro — anything ATmega32u4-based
  with native USB)
- 12x momentary push buttons
- 12x 1N4148 (or similar) diodes
- Breadboard or perfboard + wire

Steps:
1. Wire the matrix per `diagrams/wiring_diagram.svg`.
2. Flash `firmware/keyboard_hid.ino` via the Arduino IDE (Tools > Board >
   Arduino Leonardo).
3. Open a text editor on the host computer and test each button on each
   layer against `LAYOUT_DESIGN.md`.
4. Tune `DEBOUNCE_MS` and `DOUBLE_TAP_MS` in the sketch to taste.

## Possible extensions

- A 13th button (or a long-press on the layer key) for a numbers layer
- Adjustable layouts loaded from EEPROM instead of recompiling
- A 3D-printable enclosure sized to a specific hand
