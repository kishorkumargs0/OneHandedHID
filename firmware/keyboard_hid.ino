/*
  One-Handed Matrix Keyboard
  ---------------------------
  Firmware for a 4x3 button matrix that acts as a USB keyboard, designed
  for one-handed typing. Targets Arduino boards with native USB HID
  support (Leonardo, Micro, Pro Micro / ATmega32u4-based boards).

  STATUS: Designed and written, not yet tested on physical hardware.
  See README.md for what to verify first if you build this.

  Hardware assumed (see /diagrams/wiring_diagram.svg):
    - 4 rows x 3 columns of momentary push buttons (12 buttons)
    - One diode per button (cathode toward the column line) to prevent
      "ghosting" when multiple buttons are pressed at once
    - Rows wired to digital pins ROW_PINS[]
    - Columns wired to digital pins COL_PINS[]

  Behavior:
    - Buttons 1-11 type letters/space/enter depending on the active layer
    - Button 12 is the layer key:
        single press  -> toggle between Layer 1 and Layer 2
        double press (within DOUBLE_TAP_MS) -> jump to Layer 3
        single press from Layer 3 -> back to Layer 1
    - See LAYOUT_DESIGN.md for why the letters are arranged this way.
*/

#include <Keyboard.h>

// ---------------------------------------------------------------- pins

const int ROW_PINS[4] = {2, 3, 4, 5};
const int COL_PINS[3] = {6, 7, 8};

const int NUM_ROWS = 4;
const int NUM_COLS = 3;

// Index of the layer-key button within the scanned matrix (row 3, col 2
// in the 4x3 grid, i.e. the bottom-right button -> button "12").
const int LAYER_KEY_ROW = 3;
const int LAYER_KEY_COL = 2;

// ------------------------------------------------------------- timing

const unsigned long DEBOUNCE_MS = 20;     // ignore bounce/noise on a press
const unsigned long DOUBLE_TAP_MS = 400;  // window to detect a double-press

// ------------------------------------------------------------- layout
//
// 11 character keys, indexed left-to-right, top-to-bottom, skipping the
// layer key position. See LAYOUT_DESIGN.md for the reasoning behind the
// ordering on each layer.

const uint8_t LAYER_1_KEYS[11] = {
  'e', 't', 'a',
  'o', 'i', 'n',
  's', 'h', 'r',
  ' ', KEY_RETURN
};

const uint8_t LAYER_2_KEYS[11] = {
  'd', 'l', 'c',
  'u', 'm', 'w',
  'f', 'g', 'y',
  'p', 'b'
};

const uint8_t LAYER_3_KEYS[11] = {
  'v', 'k', 'j',
  'x', 'q', 'z',
  ',', '.', '?',
  KEY_BACKSPACE, KEY_TAB
};

// ------------------------------------------------------------- state

bool keyState[NUM_ROWS][NUM_COLS] = {false};
bool lastKeyState[NUM_ROWS][NUM_COLS] = {false};
unsigned long lastChangeTime[NUM_ROWS][NUM_COLS] = {0};

int currentLayer = 1;                 // 1, 2, or 3
unsigned long lastLayerPressTime = 0; // for double-tap detection

// --------------------------------------------------------------- setup

void setup() {
  for (int r = 0; r < NUM_ROWS; r++) {
    pinMode(ROW_PINS[r], OUTPUT);
    digitalWrite(ROW_PINS[r], HIGH); // idle high; we drive LOW to scan a row
  }
  for (int c = 0; c < NUM_COLS; c++) {
    pinMode(COL_PINS[c], INPUT_PULLUP); // reads LOW when pressed (closed to the driven-low row)
  }

  Keyboard.begin();
}

// ---------------------------------------------------------------- loop

void loop() {
  scanMatrix();
}

// Scans the full matrix, debounces each button, and dispatches presses.
void scanMatrix() {
  for (int r = 0; r < NUM_ROWS; r++) {
    digitalWrite(ROW_PINS[r], LOW);
    delayMicroseconds(5); // let the line settle before reading columns

    for (int c = 0; c < NUM_COLS; c++) {
      bool pressedNow = (digitalRead(COL_PINS[c]) == LOW);

      if (pressedNow != lastKeyState[r][c]) {
        lastChangeTime[r][c] = millis();
        lastKeyState[r][c] = pressedNow;
      }

      bool debounced = (millis() - lastChangeTime[r][c]) > DEBOUNCE_MS;
      if (debounced && pressedNow != keyState[r][c]) {
        keyState[r][c] = pressedNow;
        if (pressedNow) {
          onButtonDown(r, c);
        }
      }
    }

    digitalWrite(ROW_PINS[r], HIGH);
  }
}

// Called once per physical button press (debounced edge).
void onButtonDown(int row, int col) {
  if (row == LAYER_KEY_ROW && col == LAYER_KEY_COL) {
    handleLayerKeyPress();
    return;
  }

  int index = matrixIndexToKeyIndex(row, col);
  if (index < 0) return; // shouldn't happen, but guard anyway

  uint8_t key = keyForCurrentLayer(index);
  Keyboard.write(key);
}

// Converts a (row, col) matrix position into an index 0-10 into the
// layer arrays, skipping the layer key's own position.
int matrixIndexToKeyIndex(int row, int col) {
  int linear = row * NUM_COLS + col;
  int layerKeyLinear = LAYER_KEY_ROW * NUM_COLS + LAYER_KEY_COL;
  if (linear == layerKeyLinear) return -1;
  return (linear < layerKeyLinear) ? linear : linear - 1;
}

uint8_t keyForCurrentLayer(int index) {
  switch (currentLayer) {
    case 2:  return LAYER_2_KEYS[index];
    case 3:  return LAYER_3_KEYS[index];
    default: return LAYER_1_KEYS[index];
  }
}

// Single press: toggle Layer 1 <-> Layer 2.
// Double press within DOUBLE_TAP_MS: jump to Layer 3.
// Single press while on Layer 3: return to Layer 1.
void handleLayerKeyPress() {
  unsigned long now = millis();
  bool isDoubleTap = (now - lastLayerPressTime) < DOUBLE_TAP_MS;
  lastLayerPressTime = now;

  if (isDoubleTap) {
    currentLayer = 3;
  } else if (currentLayer == 3) {
    currentLayer = 1;
  } else {
    currentLayer = (currentLayer == 1) ? 2 : 1;
  }
}
