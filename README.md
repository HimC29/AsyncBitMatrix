# AsyncBitMatrix

A lightweight, fully non-blocking, and unopinionated C++ Arduino library for scanning button/keypad matrices.

Unlike traditional libraries that block execution or abstract away key states into rigid structures, `AsyncBitMatrix` returns a raw **unsigned bitmask snapshot** of the entire matrix. This gives the developer full control over timing, custom debouncing, edge-detection, and native **Multi-Key Rollover** (reading multiple keys pressed simultaneously).

## Features
* **Zero Blocking:** No `delay()` or long loops that freeze your microcontrollers.
* **Multi-Key Rollover:** Detects multiple simultaneous key combinations natively.
* **Unopinionated:** Returns raw data so you can handle press/release states exactly how you want.
* **Ultra-lightweight footprint.**

## Installation
Clone or move this folder into your Arduino `libraries/` directory.

## How It Works (The Bitmask)
The `.scan()` function returns a `uint16_t` (for up to 16 keys). Each key corresponds to a unique bit ($2^0, 2^1, 2^2, \dots$). 
* No keys pressed = `0`
* Key 0 pressed = `1`
* Key 1 pressed = `2`
* Key 0 and Key 1 pressed together = `3` ($1 + 2$)

## Quick Start Example

Copy this or get this from the examples of this project.

```cpp
#include <AsyncBitMatrix.h>

// define row and column pins
byte rows[4] = {2, 3, 4, 5};
byte cols[4] = {6, 7, 8, 9};

AsyncBitMatrix myMatrix(rows, cols, 4, 4);

uint16_t lastPressed = 0;

void setup() {
    Serial.begin(9600);
    myMatrix.begin();
    myMatrix.info();

    Serial.println("Matrix ready, press some keys!");
}

void loop() {
    uint16_t pressed = myMatrix.scan();
    if (pressed != lastPressed) {
        if (pressed != 0) {
			Serial.print("Key bitmask triggered: ");
			Serial.println(pressed);
        }
        lastPressed = pressed;
    }
}

```

# License
This project is licensed under the [MIT License](./LICENSE).
