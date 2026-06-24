#include "AsyncBitMatrix.h"

AsyncBitMatrix::AsyncBitMatrix(byte* rowPins, byte* colPins, byte numRows, byte numCols) {
	_rowPins = rowPins;
	_colPins = colPins;
	_numRows = numRows;
	_numCols = numCols;
}

void AsyncBitMatrix::begin() {
	for (byte i = 0; i < _numCols; i++) {
		pinMode(_colPins[i], INPUT_PULLUP);
	}
	for (byte i = 0; i < _numRows; i++) {
		pinMode(_rowPins[i], INPUT);
	}
}

uint16_t AsyncBitMatrix::scan() {
	uint16_t matrixState = 0;

	// loop through each row
	for (byte r = 0; r < _numRows; r++) {
		pinMode(_rowPins[r], OUTPUT);
		digitalWrite(_rowPins[r], LOW);

		// check each column
		for (byte c = 0; c < _numCols; c++) {
			if (digitalRead(_colPins[c]) == LOW) {
				int keyId = (r * _numCols) + c;
				matrixState |= (1ULL << keyId);
			}
		}
		digitalWrite(_rowPins[r], HIGH);
		pinMode(_rowPins[r], INPUT);
	}
	return matrixState;
}

void AsyncBitMatrix::info() {
    Serial.print("rowPins: ");
    for (byte i = 0; i < _numRows; i++) {
        Serial.print(_rowPins[i]);
        Serial.print(" ");
    }
    Serial.println();

    Serial.print("colPins: ");
    for (byte i = 0; i < _numCols; i++) {
        Serial.print(_colPins[i]);
        Serial.print(" ");
    }
    Serial.println();

    Serial.print("numRows: ");
    Serial.println(_numRows);
    
    Serial.print("numCols: ");
    Serial.println(_numCols);
}
