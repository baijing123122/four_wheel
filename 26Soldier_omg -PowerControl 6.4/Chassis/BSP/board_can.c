#include "board_can.h"
#include "bsp_can.h"
#include "referee.h"

void CommunicationTask(void const * argument)
{
	while(1)
	{
		SendmessagetoGambolBorad();
		vTaskDelay(10);
	}
}

void SendmessagetoGambolBorad(void)
{
	uint8_t Data[8];
	
	Data[0] = Robot_Status.shooter_barrel_heat_limit >> 8;
	Data[1] = Robot_Status.shooter_barrel_heat_limit;
	Data[2] = Robot_Status.shooter_barrel_cooling_value >> 8;
	Data[3] = Robot_Status.shooter_barrel_cooling_value;
	Data[4] = Power_Heat_Data.shooter_17mm_1_barrel_heat >> 8;
  Data[5] = Power_Heat_Data.shooter_17mm_1_barrel_heat;
	Data[6] = Robot_Status.robot_id;
	Data[7] = Robot_Status.power_management_gimbal_output;
	
	Can1_TxMessage(0,0x113,0x08,Data);
}


void Gimbol_recive (uint8_t data)
{
	gimbolflag.AutoShootflag = data>>7&1;
	gimbolflag.SingleMode = data>>6&1;
	gimbolflag.ShootMode = data>>5&1;
}
	
RC_ctrl_t rc_ctrl;
Gimbol_Flag gimbolflag;
float YawAngle;
float PitchAngle;
