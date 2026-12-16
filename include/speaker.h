#ifndef SPEAKER_H
#define SPEAKER_H

#include <Arduino.h>
#include <driver/i2s.h>

// Speaker output and melody playback API over I2S.

// Initialize I2S speaker output.
void speakerBegin();
// Play a single tone at freqHz for durationMs.
void speakerPlayTone(float freqHz, int durationMs);
// Play one full melody sequence once.
void speakerPlayMelody();
// Start continuous melody playback in a task.
void speakerStartMelody();
// Stop melody playback and clear output.
void speakerStopMelody();
// Toggle melody playback state.
void speakerToggleMelody();
// Read melody playback state.
bool speakerIsMelodyPlaying();
// Set output volume percentage (0-100).
void speakerSetVolume(uint8_t percent);
// Get current output volume percentage.
uint8_t speakerGetVolume();

#endif
