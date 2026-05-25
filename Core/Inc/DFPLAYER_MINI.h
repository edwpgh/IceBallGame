/*
 * DFPLAYER_MINI.h
 *
 *  Created on: May 16, 2020
 *      Author: controllerstech
 */

#ifndef INC_DFPLAYER_MINI_H_
#define INC_DFPLAYER_MINI_H_

#include "usart.h"
void Send_cmd (uint8_t cmd, uint8_t Parameter1, uint8_t Parameter2);
void DF_PlayFromStart(void);
void DF_Init (uint8_t volume);
void DF_Next (void);
void DF_Pause (void);
void DF_Previous (void);
void DF_Playback (void);
void DF_CheckBuffer(uint8_t byte);


void Check_Key (void);

extern volatile uint8_t DF_Finished;

typedef enum {
    DF_EVENT_NONE = 0,
    DF_EVENT_TRACK_FINISHED,
    DF_EVENT_ERROR
} DF_EventType;

void DF_SetCallback(void (*cb)(DF_EventType event));

#endif /* INC_DFPLAYER_MINI_H_ */
