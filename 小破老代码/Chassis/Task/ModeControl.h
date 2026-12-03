#ifndef __MODE_H
#define __MODE_H

#include "cmsis_os.h"
#include "main.h"
#include <stdbool.h>
#include "board_can.h"

enum RC_MOUSE
{
	RC=1,
	MOUSE=2,
	STOP=3
};

enum mode1
{
	follow=0,
	gyro=1,
};


void Mode_Control(void);
void ChassisModeCrl(RC_ctrl_t Rc,enum mode1 *Mode);
void RC_MouseControl(RC_ctrl_t Rc,enum RC_MOUSE *RCMode);

extern bool Shift_Fast_Flag,RestUIflag,ShuaitouFlag,Shuaitou;//Gyrate_Fast_Flag
extern enum RC_MOUSE rc_mouse;
extern enum mode1 ChassisMode;

#endif
