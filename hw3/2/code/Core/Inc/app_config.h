/*
 * app_config.h
 *
 *  Created on: Oct 4, 2025
 *      Author: ziyan
 */

#ifndef INC_APP_CONFIG_H_
#define INC_APP_CONFIG_H_

#include "main.h"

// Hardware mapping
// Buzzer
// TIM1_CH2
extern TIM_HandleTypeDef htim1;
#define BUZZER_TIMER_HANDLE (&htim1)
#define BUZZER_TIMER_CHANNEL TIM_CHANNEL_2

// Buzzer timer frequency is 84 MHz
#define BUZZER_TIMER_FREQUENCY  (84U * 1000000U)

// Microphone
// PA8
#define MICROPHONE_GPIO_PORT GPIOA
#define MICROPHONE_GPIO_PIN GPIO_PIN_8


// EXTI Lines
#define MICROPHONE_EXTI_IRQn EXTI9_5_IRQn

#define MICROPHONE_ACTIVE_HIGH

#ifdef MICROPHONE_ACTIVE_HIGH
	#define MICROPHONE_IDLE_LEVEL GPIO_PIN_RESET
	#define MICROPHONE_ACTIVE_LEVEL GPIO_PIN_SET
#else
	#define MICROPHONE_IDLE_LEVEL GPIO_PIN_SET
	#define MICROPHONE_ACTIVE_LEVEL GPIO_PIN_RESET
#endif


// Base Timer Line
// TIM2
extern TIM_HandleTypeDef htim2;
#define BASE_TIMER_HANDLE (&htim2)
#define BASE_TIMER_HANDLE_INSTANCE TIM2


// Timing
#define IRQ_GUARD_MS 	150U	// Min EXTI interrupt request gap
// Time gap between notes percentage, number part ranges from 0 to 100.
#define NOTE_GAP_PERCENT_NUMBER 	10U

// Cannot be equal to 0, otherwise MTPSM will never gets back to ARMED
#define MICROPHONE_EXTRA_IDLE_MS  50U // Mic to remain idle state after playing a song


// Music
#define SONG_LONDON_BRIDGE_BPM 120U


#endif /* INC_APP_CONFIG_H_ */
