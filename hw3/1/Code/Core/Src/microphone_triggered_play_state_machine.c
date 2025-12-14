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

static volatile MicrophoneTriggeredPlayState s_state = MTPSM_ARMED;
static volatile uint32_t s_last_irq_ms = 0U;


void mtpsm_init(void) {
	s_state = MTPSM_ARMED;
	s_last_irq_ms = 0U;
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
	s_state = MTPSM_REQUESTED;

	mtpsm_microphone_disable_irq();
}

void mtpsm_step(void){
	switch(s_state) {
	case MTPSM_ARMED:
		// Do nothing
		break;

	case MTPSM_REQUESTED:

		// Start playing
		s_state = MTPSM_PLAYING;
		buzzer_play_song(SONG_LONDON_BRIDGE, SONG_LONDON_BRIDGE_COUNT);

		// Finished playing
		s_state = MTPSM_WAITING_FOR_MICROPHONE_IDLE;

		break;
	case MTPSM_PLAYING:
		// Blocking at MTPSM_REQUESTED
		// do nothing
		break;

	case MTPSM_WAITING_FOR_MICROPHONE_IDLE:
		// Microphone is not IDLE
		if (
				HAL_GPIO_ReadPin(MICROPHONE_GPIO_PORT, MICROPHONE_GPIO_PIN) !=
						MICROPHONE_IDLE_LEVEL
		) {
			// Do nothing
			break;
		}
		// Microphone returns to idle
		// Extra idle maintaining time
		HAL_Delay(MICROPHONE_EXTRA_IDLE_MS);
		mtpsm_microphone_enable_irq();
		s_state = MTPSM_ARMED; // Return to ARMED state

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
