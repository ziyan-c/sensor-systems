/*
 * buzzer.c
 *
 *  Created on: Oct 3, 2025
 *      Author: ziyan
 */
#include "buzzer.h"

extern TIM_HandleTypeDef htim1;

// Clock frequency is 84 MHz
static const uint32_t TIMER_CLOCK_FREQUENCY = 84 * 1000000;

void buzzer_initialize(void) {
	HAL_TIM_PWM_Start(BUZZER_TIM, BUZZER_CHANNEL);

	// Mute
	// Set CCR to 0
	__HAL_TIM_SET_COMPARE(BUZZER_TIM, BUZZER_CHANNEL, 0);
}

void buzzer_set_frequency(uint32_t frequency) {
	if (frequency == 0) {
		// mute
		buzzer_mute();
		return;
	}

	// How many ticks to go before making a real move output
	// period_ticks = f_timer_clock / f_pwm
	// period_ticks == (PSC + 1) * (ARR + 1)
	uint64_t period_ticks = ((uint64_t)TIMER_CLOCK_FREQUENCY) / frequency;

	// PSC and ARR go from 0 to 65535
	// psc_p1(plus 1) should go from 1 to 65536
	uint32_t psc_p1 = period_ticks / 65536U;
	uint32_t psc = 0;
	if (psc_p1 == 0U) {
		// Too small, underflow
		psc = 0U;
	} else if (psc_p1 > 65536U) {
		// Too large, overflow
		psc = 65535U;
	} else {
		// Ok
		psc = psc_p1 - 1U;
	}

	uint32_t arr_p1 = period_ticks / (psc + 1U);
	uint32_t arr = 0U;
	if (arr_p1 == 0U) {
		// Too small, underflow
		arr = 0U;
	} else if (arr_p1 > 65536U) {
		// Too large, overflow
		arr = 65535U;
	} else {
		// Ok
		arr = arr_p1 - 1U;
	}

	// Apply the newly calculated values of PSC and ARR
	__HAL_TIM_SET_PRESCALER(BUZZER_TIM, psc);
	__HAL_TIM_SET_AUTORELOAD(BUZZER_TIM, arr);
}

void buzzer_restore_loudness(void) {
	uint32_t arr = __HAL_TIM_GET_AUTORELOAD(BUZZER_TIM);
	uint32_t ccr = (arr + 1U) / 2U;
	__HAL_TIM_SET_COMPARE(BUZZER_TIM, BUZZER_CHANNEL, ccr);
}

void buzzer_mute(void) {
	__HAL_TIM_SET_COMPARE(BUZZER_TIM, BUZZER_CHANNEL, 0);
}

void buzzer_play_note(uint32_t frequency, uint32_t duration_ms) {
	// Restore to highest level of loudness
	buzzer_restore_loudness();

	buzzer_set_frequency(frequency);
	HAL_Delay(duration_ms);

	// Mute
	buzzer_mute();
}

void buzzer_play_song(const Note* song, uint32_t number_of_notes) {
	for (uint32_t i = 0; i < number_of_notes; i++) {
		buzzer_play_note(song[i].frequency, song[i].duration_ms);

		// Gap between notes, muting
		// 10% of the duration
		uint32_t gap = song[i].duration_ms * 0.1;
		if (gap > 0U) {
			buzzer_mute();
			HAL_Delay(gap);
		}
	}
}

