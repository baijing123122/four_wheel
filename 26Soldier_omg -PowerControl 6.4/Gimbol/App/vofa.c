#include "vofa.h"
#include "usart.h"

void Vofa_Data(void)
{
	sendarray[9].v_u8[0] = 0x00;
  sendarray[9].v_u8[1] = 0x00;
  sendarray[9].v_u8[2] = 0x80;
  sendarray[9].v_u8[3] = 0x7f;
  sendarray[0].vip = HeatControl.Shoot_able;
	sendarray[1].vip = HeatControl.CurHeat17;
  sendarray[2].vip = Shoot_Data.Shooter_17mm_1_barrel_heat;
  sendarray[3].vip = Shoot_Data.Shooter_barrel_heat_limit;
  sendarray[4].vip = 0;
  sendarray[5].vip = 0;
  sendarray[6].vip = 0;
  sendarray[7].vip = 0;
  sendarray[8].vip = 0;
	
	HAL_UART_Transmit_DMA(&huart1, &sendarray[0].v_u8[0], 40);
}

TypedefVofa sendarray[10];
