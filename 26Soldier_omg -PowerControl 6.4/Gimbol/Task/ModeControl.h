#ifndef __MODE__H
#define __MODE__H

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
void RC_MouseControl(RC_ctrl_t Rc,enum RC_MOUSE *RCMode);
void ShootModeControl(enum RC_MOUSE * rc_mouse_, SHOOTMODE * shootmode_);

extern bool Shuaitou,Single_Mode;
extern enum RC_MOUSE rc_mouse;
extern SHOOTMODE shootmode;
extern AUTO_AIM auto_aim;
extern uint8_t ShuaitouFlag;
#endif
