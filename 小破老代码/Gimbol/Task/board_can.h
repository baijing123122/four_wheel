#ifndef __BOARD_H
#define __BOARD_H

#include "cmsis_os.h"
#include "main.h"
#include <math.h>
#include "bsp_can.h"
#include "remote_control.h"

typedef struct
{
	uint8_t ShootMode;
	uint8_t AutoShootflag;
	uint8_t SingleMode;
	//uint8_t  add..
	
}Gimbol_Flag;

void Communication(RC_ctrl_t* RC);
void Communication2(void);
uint8_t UI_Send(Gimbol_Flag * gmfg);

extern uint8_t Robot_id,Gimbal_Output;
extern Gimbol_Flag gimbolflag;

#endif
