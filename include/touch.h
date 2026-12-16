#ifndef TOUCH_H
#define TOUCH_H

#include <Arduino.h>

// Touch input helper with optional digital fallback and edge tracking.

class TouchSensor {
public:
	// Initialize pin and configure auto-threshold calibration.
	void begin(uint8_t pin, uint16_t threshold = 35);
	// Refresh raw and debounced touch state.
	void update();
	// Returns true once on touch press edge.
	bool wasTouched();
	// Returns current debounced touch state.
	bool isTouched() const;
	// Returns latest raw touch/digital sample.
	uint16_t lastRawValue() const;

private:
	uint8_t touchPin = 0;
	uint16_t touchThreshold = 35;
	uint16_t rawValue = 0;
	bool useDigitalFallback = false;
	bool touched = false;
	bool touchEdge = false;
	unsigned long lastEdgeMs = 0;
	unsigned long lastDebugMs = 0;
};

#endif
