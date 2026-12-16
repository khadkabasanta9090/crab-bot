#include "touch.h"

// Touch sensor implementation with calibration, debounce, and edge detection.

void TouchSensor::begin(uint8_t pin, uint16_t threshold)
{
	touchPin = pin;
	pinMode(touchPin, INPUT_PULLUP);

	// Auto-calibrate baseline for capacitive touch.
	uint32_t sum = 0;
	for (uint8_t i = 0; i < 16; i++) {
		sum += touchRead(touchPin);
		delay(2);
	}
	uint16_t baseline = (uint16_t)(sum / 16);
	rawValue = baseline;

	if (baseline < 5) {
		// Some modules are digital-only; fallback to GPIO read mode.
		useDigitalFallback = true;
		touchThreshold = threshold;
	} else {
		useDigitalFallback = false;
		uint16_t autoThreshold = (uint16_t)(baseline * 0.75f);
		touchThreshold = (threshold > 0) ? threshold : autoThreshold;
		if (touchThreshold >= baseline) {
			touchThreshold = autoThreshold;
		}
	}

	touched = false;
	touchEdge = false;
	lastEdgeMs = 0;
	lastDebugMs = 0;
}

void TouchSensor::update()
{
	// Read either digital or capacitive source depending on startup detection.
	bool nowTouched;
	if (useDigitalFallback) {
		rawValue = digitalRead(touchPin);
		nowTouched = (rawValue == LOW);
	} else {
		rawValue = touchRead(touchPin);
		nowTouched = (rawValue < touchThreshold);
	}

	touchEdge = false;
	unsigned long now = millis();
	if (now - lastDebugMs > 1000) {
		Serial.print("Touch raw=");
		Serial.print(rawValue);
		Serial.print(" thr=");
		Serial.print(touchThreshold);
		Serial.print(" mode=");
		Serial.print(useDigitalFallback ? "digital" : "capacitive");
		Serial.print(" touched=");
		Serial.println(nowTouched ? "1" : "0");
		lastDebugMs = now;
	}

	if (nowTouched != touched && (now - lastEdgeMs) > 80) {
		touched = nowTouched;
		lastEdgeMs = now;
		if (touched) {
			touchEdge = true;
		}
	}
}

bool TouchSensor::wasTouched()
{
	bool edge = touchEdge;
	touchEdge = false;
	return edge;
}

bool TouchSensor::isTouched() const
{
	return touched;
}

uint16_t TouchSensor::lastRawValue() const
{
	return rawValue;
}
