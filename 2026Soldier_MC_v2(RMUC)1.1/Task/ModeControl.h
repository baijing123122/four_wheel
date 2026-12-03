#ifndef __MODE_H
#define __MODE_H

#include "cmsis_os.h"
#include "main.h"
#include <stdbool.h>
#include "remote_control.h"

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
	gyro1=2,
	Fly
};

typedef enum
{
	Stop,
	Prepare,
	Prepare1,
	AllFire,
	AllFire1,
	SingleFire,
	BurstFire
}SHOOTMODE;

typedef enum
{
	Enable=1,
	Disable=0
}AUTO_AIM;



void Mode_Control(void);
void ChassisModeCrl(RC_ctrl_t Rc,enum mode1 *Mode);
void RC_MouseControl(RC_ctrl_t Rc,enum RC_MOUSE *RCMode);
void ShootModeControl(enum RC_MOUSE * rc_mouse_, SHOOTMODE * shootmode_);
extern bool Shift_Fast_Flag,RestUIflag,ShuaitouFlag,DiancFlag,Shuaitou,Single_Mode,must_fire;
extern enum RC_MOUSE rc_mouse;
extern enum mode1 ChassisMode;
extern SHOOTMODE shootmode;
extern AUTO_AIM auto_aim;


#endif
