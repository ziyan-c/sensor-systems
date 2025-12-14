/*
 * song_player.h
 *
 *  Created on: Oct 4, 2025
 *      Author: ziyan
 */

#ifndef INC_SONG_PLAYER_STATE_MACHINE_H_
#define INC_SONG_PLAYER_STATE_MACHINE_H_

#include "main.h"
#include "note.h"
#include <stdbool.h>

typedef enum {
	SPSM_IDLE,	// Idle state
	SPSM_NOTE,	// Playing a note
	SPSM_GAP	// Gap between notes
}SongPlayerState;


void spsm_init(void);
void spsm_start(const Note* song, uint32_t count); // Non-blocking play a song
// At the frequency of 1kHz => 1ms tick
void spsm_on_tick_1ms(void);

bool spsm_is_busy(void);

#endif /* INC_SONG_PLAYER_STATE_MACHINE_H_ */
