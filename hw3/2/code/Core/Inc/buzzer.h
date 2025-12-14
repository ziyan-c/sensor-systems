#pragma once

#include "main.h"
#include "note.h"

// Mute
void buzzer_initialize(void);

void buzzer_set_frequency(uint32_t frequency);

void buzzer_mute(void);

// Restore loudness to highest level -- 50% DC
// by setting the value of CCR
void buzzer_restore_loudness(void);

// Blocking
void buzzer_play_note(uint32_t frequency, uint32_t duration_ms);

// Blocking
void buzzer_play_song(const Note* song, uint32_t length_of_notes);
