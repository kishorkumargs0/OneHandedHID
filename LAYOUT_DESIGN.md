# Key Layout Design

## Hardware assumption

A 4x3 matrix of momentary push buttons (12 buttons total), wired with
standard diode-isolated matrix scanning (4 rows, 3 columns, one diode per
button to prevent "ghost" key presses when multiple buttons are held at
once). This is the same wiring approach used in most mechanical keyboards
and macro pads, so parts and guides for it are easy to find.

Physical layout (as the user's hand would rest over it):

```
[ 1 ] [ 2 ] [ 3 ]
[ 4 ] [ 5 ] [ 6 ]
[ 7 ] [ 8 ] [ 9 ]
[10 ] [11 ] [ LAYER ]
```

Button 12 (bottom-right) is reserved as the **layer toggle**, not a
character key. This is a deliberate accessibility choice: rather than
requiring the user to *hold* a shift-style key with one finger while
pressing another key with a different finger (which assumes spare fingers
and grip stamina), pressing the layer key *latches* the layout into Layer 2
until pressed again. One button press, not a sustained two-finger hold.

## Layers

**Layer 1 (default) — most frequent letters + space/enter/backspace**

| Button | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|--------|---|---|---|---|---|---|---|---|---|----|----|
| Key    | E | T | A | O | I | N | S | H | R | SPACE | ENTER |

These are the 9 most frequent letters in English text (E T A O I N S H R,
in standard letter-frequency order), so the most common keystrokes need
the least layer-switching.

**Layer 2 — remaining letters + backspace/symbols**

| Button | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|--------|---|---|---|---|---|---|---|---|---|----|----|
| Key    | D | L | C | U | M | W | F | G | Y | P | B |

**Layer 3 — accessed by double-tapping the layer key — final letters + punctuation**

| Button | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|--------|---|---|---|---|---|---|---|---|---|----|----|
| Key    | V | K | J | X | Q | Z | , | . | ? | BACKSPACE | TAB |

Single press of button 12 toggles Layer 1 <-> Layer 2.
Double-tap (two presses within 400ms) of button 12 jumps to Layer 3, and
a single press from Layer 3 returns to Layer 1.

This gets every letter, space, enter, backspace, tab, and basic
punctuation onto 12 physical buttons, reachable with at most one layer
switch for any letter, and zero layer switches for the 9 most common
letters in English.

## Why this ordering, specifically

Letter frequency ordering on Layer 1 is the actual design decision worth
highlighting: it minimizes the *average* number of button presses needed
to type real English text, not just the worst case. A layout that put A-I
on Layer 1 alphabetically would be easier to memorize at first glance, but
would push extremely common letters like T, N, S, and R onto a second
layer, which adds real friction for someone who may have limited stamina
for repeated presses.

## Adjustability

The mapping lives in one array near the top of `firmware/keyboard_hid.ino`
(`LAYER_1_KEYS`, `LAYER_2_KEYS`, `LAYER_3_KEYS`), specifically so it can be
re-ordered for a specific user's needs, e.g. swapping in their most-used
words' letters, or moving frequently-needed punctuation earlier, without
touching the scanning or HID logic at all.
