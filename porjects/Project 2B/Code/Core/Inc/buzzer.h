#pragma once

#include "main.h"

// Buzzer is at TIM1_CH2
#define BUZZER_TIM (&htim1)
#define BUZZER_CHANNEL TIM_CHANNEL_2

typedef struct {
	uint16_t frequency;
	uint16_t duration_ms;
}Note;

// Mute
void buzzer_initialize(void);

void buzzer_set_frequency(uint32_t frequency);

void buzzer_mute(void);

// Restore loudness to highest level -- 50% DC
// by setting the value of CCR
void buzzer_restore_loudness(void);

void buzzer_play_note(uint32_t frequency, uint32_t duration_ms);

void buzzer_play_song(const Note* song, uint32_t length_of_notes);
