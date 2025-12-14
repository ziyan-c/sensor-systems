/*
 * song_player_state_machine.c
 *
 *  Created on: Oct 4, 2025
 *      Author: ziyan
 */

#include "song_player_state_machine.h"
#include "buzzer.h"
#include "app_config.h"
#include <stdbool.h>

static const Note* s_song = NULL;
static uint32_t s_length = 0U;
static volatile uint32_t s_index = 0U;

static volatile uint32_t s_ms_left = 0U;
static volatile bool s_is_busy = false;
static volatile SongPlayerState s_state = SPSM_IDLE;

void spsm_init(void) {
	s_song = NULL;
	s_length = 0U;
	s_index = 0U;
	s_ms_left = 0U;
	s_is_busy = false;
	s_state = SPSM_IDLE;
}

static inline uint32_t calculate_gap_ms(uint32_t duration_ms) {
	return duration_ms * NOTE_GAP_PERCENT_NUMBER / 100U;
}

void spsm_start(const Note* song, uint32_t count) {
	// Start the first step of playing a song
	if (!song || !count) {
		// Song or lengh does NOT exist
		s_is_busy = false;
		s_state = SPSM_IDLE;
		return;
	}

	// Start playing
	s_song = song;
	s_length = count;
	s_index = 0U;
	s_is_busy = true;

	uint32_t frequency = s_song[s_index].frequency;
	uint32_t duration_ms = s_song[s_index].duration_ms;

	if (!frequency) {
		buzzer_mute();
	} else {
		buzzer_set_frequency(frequency);
		buzzer_restore_loudness();
	}

	s_ms_left = duration_ms;
	s_state = SPSM_NOTE;
}

bool spsm_is_busy(void) {
	return s_is_busy;
}

void spsm_on_tick_1ms(void) {
	switch(s_state) {
	case SPSM_IDLE:
		// Do nothing
		break;

	case SPSM_NOTE:
		// Is playing a note
		if (s_ms_left) {
			s_ms_left--;
			break;
		}

		// Finished playing the note, entering GAP state
		s_state = SPSM_GAP;
		buzzer_mute();
		// More time to stay silent
		s_ms_left = calculate_gap_ms(s_song[s_index].duration_ms);

		break;

	case SPSM_GAP:
		// Gap between notes
		if (s_ms_left) {
			s_ms_left--;
			break;
		}

		// Finished Gapping, proceeding to next note
		s_state = SPSM_NOTE;
		s_index++;
		if (s_index >= s_length) {
			// Reached the end of a song
			// Finishing playing
			s_state = SPSM_IDLE;
			s_is_busy = false;
			buzzer_mute();
			break;
		}
		// Playing next note
		uint32_t frequency = s_song[s_index].frequency;
		uint32_t duration_ms = s_song[s_index].duration_ms;

		// Frequency
		if (!frequency) {
			buzzer_mute();
		} else {
			buzzer_set_frequency(frequency);
			buzzer_restore_loudness();
		}
		// Durations_ms
		s_ms_left = duration_ms;

		break;
	default:
		// Unexpected case: reset to IDLE
		s_state = SPSM_IDLE;
		s_is_busy = false;
		buzzer_mute();

		break;
	}
}
