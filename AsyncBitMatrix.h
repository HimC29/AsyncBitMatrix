#ifndef ASYNC_BIT_MATRIX_H
#define ASYNC_BIT_MATRIX_H

#include <Arduino.h>

class AsyncBitMatrix {
	public:
		AsyncBitMatrix(byte* rowPins, byte* colPins, byte numRows, byte numCols);

		void begin();
		void info();
		uint16_t scan();

	private:
		byte* _rowPins;
		byte* _colPins;
		byte _numRows;
		byte _numCols;
};

#endif
