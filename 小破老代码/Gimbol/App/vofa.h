#ifndef __VOFA__H
#define __VOFA__H

#include "ShootControl.h"
#include "INS_Task.h"
#include "GimbolControl.h"

typedef union
{
 float vip;
 uint8_t  v_u8[4];
}TypedefVofa; 

void Vofa_Data(void);

extern TypedefVofa sendarray[10];
#endif
