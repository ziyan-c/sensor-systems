/*
 * microphone_state_machine.h
 *
 *  Created on: Oct 4, 2025
 *      Author: ziyan
 */

#ifndef INC_MICROPHONE_TRIGGERED_PLAY_STATE_MACHINE_H_
#define INC_MICROPHONE_TRIGGERED_PLAY_STATE_MACHINE_H_


typedef enum {
	MTPSM_ARMED,	// Ready to play
	MTPSM_REQUESTED,	// Already received request by EXTI
	MTPSM_PLAYING,	// Playing
	MTPSM_WAITING_FOR_MICROPHONE_IDLE	// Finished playing, waiting for mic idle
}MicrophoneTriggeredPlayState;


void mtpsm_init(void);
void mtpsm_on_exti(void); // Called by EXTI
void mtpsm_step(void);	// Moving step forward
MicrophoneTriggeredPlayState mtpsm_get_state(void);

void mtpsm_microphone_disable_irq(void);
void mtpsm_microphone_enable_irq(void);

void mtpsm_on_tick_1ms(void);

#endif /* INC_MICROPHONE_TRIGGERED_PLAY_STATE_MACHINE_H_ */
