#pragma once

#include "app_config.h"

typedef struct {
	uint16_t frequency;
	uint16_t duration_ms;
}Note;

// Notes
#define NOTE_C4   262
#define NOTE_D4   294
#define NOTE_E4   330
#define NOTE_F4   349
#define NOTE_G4   392
#define NOTE_A4   440
#define NOTE_B4   494

#define NOTE_C5   523
#define NOTE_D5   587
#define NOTE_E5   659
#define NOTE_F5   698
#define NOTE_G5   784
#define NOTE_A5   880
#define NOTE_B5   988

#define NOTE_REST  0



// Quarter Note
// Duration of a quarter note * BPM(Beats per minute) == One minute
// Duration of a quarter note = 60 000 / BPM (in ms)
#define QUARTER_NOTE_MS(BPM)      (60000u / (BPM))
// Eighth Note
#define EIGHTH_NOTE_MS(BPM)      (QUARTER_NOTE_MS(BPM) / 2u)
// half Note
#define HALF_NOTE_MS(BPM)      (QUARTER_NOTE_MS(BPM) * 2u)

// Dotted Quarter Note == 1.5 beats
#define DOTTED_QUARTER_NOTE_MS(BPM)     (QUARTER_NOTE_MS(BPM) + EIGHTH_NOTE_MS(BPM))
