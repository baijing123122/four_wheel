#include "board_can.h"
#include "INS_Task.h"
#include "GimbolControl.h"

void CommuncationTask(void const * argument)
{
	while(1)
	{
		Communication(&rc_ctrl);
		Communication2();
		vTaskDelay(10);
	}
}

void Communication(RC_ctrl_t* RC)
{
	uint8_t Data[8];
	
	Data[0]=RC->rc.ch[0]>>8;
	Data[1]=RC->rc.ch[0]&0x00FF;
	Data[2]=RC->rc.ch[1]>>8;
	Data[3]=RC->rc.ch[1]&0x00FF;
	Data[4]=RC->key.v>>8;
	Data[5]=RC->key.v&0x00FF;
	Data[6]=RC->rc.s[0];	
	Data[7]=UI_Send(&gimbolflag);

	Can1_TxMessage(0,0x111,0x08,Data);
	
}

void Communication2(void)
{
	uint8_t Data[8];
	Data[0] = (int16_t)(INS_angle_deg[0] * 100) >> 8;
	Data[1] = (int16_t)INS_angle_deg[0] *100;
	Data[2] = (int16_t)(INS_angle_deg[2] * 100) >> 8;
	Data[3] = (int16_t)INS_angle_deg[2] *100;
	Data[4] = rc_ctrl.rc.ch[4]>>8;
	Data[5] = rc_ctrl.rc.ch[4]&0x00FF;
	Data[6] = (int16_t)(Gimbol_Motor[0].Position) >> 8;
	Data[7] = (int16_t)(Gimbol_Motor[0].Position);
	Can1_TxMessage(0,0x112,0x08,Data);
}


uint8_t UI_Send(Gimbol_Flag * gmfg)
{
	return 		(uint8_t)(gmfg->ShootMode<<5) + 
						(uint8_t)(gmfg->SingleMode<<6) +
						(uint8_t)(gmfg->AutoShootflag<<7);
}

uint8_t Robot_id,Gimbal_Output;
Gimbol_Flag gimbolflag;

	
