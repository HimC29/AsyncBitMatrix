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
