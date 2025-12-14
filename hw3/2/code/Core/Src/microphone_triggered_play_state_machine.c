/*
 * microphone_triggered_play_state_machine.c
 *
 *  Created on: Oct 4, 2025
 *      Author: ziyan
 */

#include "microphone_triggered_play_state_machine.h"
#include "app_config.h"
#include "song_london_bridge.h"
#include "main.h"
#include "buzzer.h"
#include "song_player_state_machine.h"

static volatile MicrophoneTriggeredPlayState s_state = MTPSM_ARMED;
static volatile uint32_t s_last_irq_ms = 0U;
static volatile uint32_t s_idle_ms_left = 0U; // Mic stays IDLE, ms left

void mtpsm_init(void) {
	s_state = MTPSM_ARMED;
	s_last_irq_ms = 0U;
	s_idle_ms_left = 0U;
}
void mtpsm_on_exti(void) {
	uint32_t now = HAL_GetTick();
	if (now - s_last_irq_ms < IRQ_GUARD_MS) {
		// IRQ triggering guard
		return;
	}
	s_last_irq_ms = now;

	if(s_state != MTPSM_ARMED) {
		// Only in MTPSM_ARMED can trigger the event
		return;
	}

	// ARMED
	s_state = MTPSM_REQUESTED;
	mtpsm_microphone_disable_irq();
}

void mtpsm_step(void){
	switch(s_state) {
	case MTPSM_ARMED:
		// Do nothing
		break;

	case MTPSM_REQUESTED:

		s_state = MTPSM_PLAYING;
		spsm_start(SONG_LONDON_BRIDGE, SONG_LONDON_BRIDGE_COUNT);

		break;
	case MTPSM_PLAYING:
		// Non-blocking play
		if (!spsm_is_busy() ) {
			// SongPlayer not busy, finished playing of a song
			s_state = MTPSM_WAITING_FOR_MICROPHONE_IDLE;
		}

		break;

	case MTPSM_WAITING_FOR_MICROPHONE_IDLE:
		if (s_idle_ms_left == 0U) {
			// Fresh
			// Not in countdown mode
			if (HAL_GPIO_ReadPin(MICROPHONE_GPIO_PORT, MICROPHONE_GPIO_PIN) == MICROPHONE_IDLE_LEVEL){
				// Mic idle
				// Entering Countdown mode
				s_idle_ms_left = MICROPHONE_EXTRA_IDLE_MS;
			}

			break;
		}

		if (HAL_GPIO_ReadPin(MICROPHONE_GPIO_PORT, MICROPHONE_GPIO_PIN) != MICROPHONE_IDLE_LEVEL) {
			// Mic not idle, becomes busy again
			// Reset to fresh
			s_idle_ms_left = 0U;
			break;
		}

		break;
	default:
		// Unexpected case
		s_state = MTPSM_ARMED;	// Reset to ARMED state
		break;
	}
}

MicrophoneTriggeredPlayState mtpsm_get_state(void) {
	return s_state;
}

void mtpsm_microphone_disable_irq(void) {
	HAL_NVIC_DisableIRQ(MICROPHONE_EXTI_IRQn);
	__HAL_GPIO_EXTI_CLEAR_IT(MICROPHONE_GPIO_PIN);
	NVIC_ClearPendingIRQ(MICROPHONE_EXTI_IRQn);
}

void mtpsm_microphone_enable_irq(void) {
	__HAL_GPIO_EXTI_CLEAR_IT(MICROPHONE_GPIO_PIN);
	NVIC_ClearPendingIRQ(MICROPHONE_EXTI_IRQn);

	HAL_NVIC_EnableIRQ(MICROPHONE_EXTI_IRQn);
}

void mtpsm_on_tick_1ms(void) {
	if (s_state != MTPSM_WAITING_FOR_MICROPHONE_IDLE) {
		return;
	}

	if (!s_idle_ms_left) {
		// Fresh state, not in countdown mode
		return;
	}

	if (HAL_GPIO_ReadPin(MICROPHONE_GPIO_PORT, MICROPHONE_GPIO_PIN) != MICROPHONE_IDLE_LEVEL) {
		// Not in idle state
		// Mic busy
		s_idle_ms_left = 0U;
		return;
	}

	// Countdown mode & Mic not busy
	s_idle_ms_left--;
	if(s_idle_ms_left == 0U) {
		// Countdown finished
		mtpsm_microphone_enable_irq();
		s_state = MTPSM_ARMED;
	}
}
