/*
 * defines.h
 *
 *  Created on: Apr 28, 2026
 *      Author: Payam Ghasemi
 */

#ifndef INC_DEFINES_H_
#define INC_DEFINES_H_

//#define

// Main to step motor notifs
#define LOAD_THE_BALL	      (0x01 << 0)
#define LIFT_THE_MOTORS		  (0x01 << 1)
#define BONUS_EFFECT_COMPLETE (0x01 << 2)
#define DROP_THE_MOTORS       (0x01 << 3)

// step motor to main notifs
#define LOAD_COMPLETE         (0x01 << 0)
//Main to Led Notifs
#define LOSE_Mode             (0x01 << 0)
// Main to MaxTask
#define Win_Display           (0x01 << 0)

#endif /* INC_DEFINES_H_ */
