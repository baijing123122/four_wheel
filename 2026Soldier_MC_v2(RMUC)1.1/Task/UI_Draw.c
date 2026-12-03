#include "UI_Draw.h"
#include "usart.h"
#include "ModeControl.h"
#include "ChassisControl.h"
#include "INS_Task.h"
#include "ShootControl.h"

#define Max(a,b) ((a) > (b) ? (a) : (b))
#define Robot_ID_Current Robot_Status.robot_id // Robot_ID_Red_Infantry5 Robot_ID_Blue_Infantry5

/* Private variables ---------------------------------------------------------*/
/* 裁判系统串口双缓冲区 */
uint8_t Referee_Buffer[2][REFEREE_USART_RX_BUF_LENGHT];

extern DMA_HandleTypeDef hdma_usart6_rx;
extern DMA_HandleTypeDef hdma_usart6_tx;

/* 裁判系统接收数据队列 */
fifo_s_t Referee_FIFO;
uint8_t Referee_FIFO_Buffer[REFEREE_FIFO_BUF_LENGTH];

/* protocol解析包结构体 */
unpack_data_t Referee_Unpack_OBJ;

uint16_t UI_PushUp_Counter =0;

void UITask(void const* argument)
{
	while (1)
	{
		vTaskDelay(10);
		Referee_UnpackFifoData(&Referee_Unpack_OBJ, &Referee_FIFO);
		if(UI_PushUp_Counter<1000)
			
		
		
		
		{
			//if(UI_PushUp_Counter%3 == 0 )	show_();
			if(UI_PushUp_Counter%11 == 0) Sightglass_static_show();
			if(UI_PushUp_Counter%13 == 0) Sightglass1_static_show();
			if(UI_PushUp_Counter%7  == 0) Sightglass2_static_show();
			if(UI_PushUp_Counter%47 == 0) Sightglass3_static_show();
			if(UI_PushUp_Counter%17 == 0) Show_CAP_static();
			if(UI_PushUp_Counter%19 == 0) Show_Single_static();
			if(UI_PushUp_Counter%31 == 0) Show_Bullet_static();
			if(UI_PushUp_Counter%23 == 0) Show_Fire_static();
			if(UI_PushUp_Counter%29 == 0) Show_Gyro_static();
			if(UI_PushUp_Counter%41 == 0) Show_DanCang_static();
		}
		else
		{
			if(UI_PushUp_Counter%5 == 0) Sightglass_flash_show();
			if(UI_PushUp_Counter%7 == 0) Show_DanCang_flash();
			if(UI_PushUp_Counter%3 == 0) Show_Pitch_flash();
		}
	
		if(UI_PushUp_Counter>30000) UI_PushUp_Counter=1000;
	
		if(RestUIflag) UI_PushUp_Counter =0;
		UI_PushUp_Counter++;
	}
}

void Sightglass_static_show(void)
{
		UI_Draw_Rectangle(&UI_Graph7.Graphic[0], "11", UI_Graph_Add, 1, UI_Color_Green,7,  43,565+45,  53+102,565);
		UI_Draw_Rectangle(&UI_Graph7.Graphic[1], "12", UI_Graph_Add, 1, UI_Color_Green,7, 200,565+45, 200+185,565);
		UI_Draw_Rectangle(&UI_Graph7.Graphic[2], "13", UI_Graph_Add, 1, UI_Color_Green,5,1084,682+45,1084+133,682);
		UI_Draw_Rectangle(&UI_Graph7.Graphic[3], "14", UI_Graph_Add, 1, UI_Color_Green,5, 755,682+45, 755+110,682);
		UI_Draw_Line (&UI_Graph7.Graphic[4], "15", UI_Graph_Add, 0, UI_Color_Yellow,40,54,770,382,770); 
		UI_Draw_Float(&UI_Graph7.Graphic[5], "16", UI_Graph_Add, 0, UI_Color_Green, 30, 6,  3,388,780,3.1592);
		UI_Draw_Int  (&UI_Graph7.Graphic[6], "17", UI_Graph_Add, 0, UI_Color_Orange,45, 8,150,680, 99);
		UI_PushUp_Graphs(7, &UI_Graph7, Robot_ID_Current);
}

void Sightglass1_static_show(void)
{
		UI_Draw_Line(&UI_Graph7.Graphic[0], "20", UI_Graph_Add, 0, UI_Color_Pink,  5,  948+3-9, 540-50+12, 952+3-9, 540-50+12);       //510 950
		UI_Draw_Line(&UI_Graph7.Graphic[1], "21", UI_Graph_Add, 0, UI_Color_Green, 2,  920+3-9, 540-50+12, 935+3-9, 555-50+12); 
		UI_Draw_Line(&UI_Graph7.Graphic[2], "22", UI_Graph_Add, 0, UI_Color_Green, 2,  920+3-9, 540-50+12, 935+3-9, 525-50+12); 
		UI_Draw_Line(&UI_Graph7.Graphic[3], "23", UI_Graph_Add, 0, UI_Color_Green, 2,  980+3-9, 540-50+12, 965+3-9, 555-50+12); 
		UI_Draw_Line(&UI_Graph7.Graphic[4], "24", UI_Graph_Add, 0, UI_Color_Green, 2,  980+3-9, 540-50+12, 965+3-9, 525-50+12); 
		UI_Draw_Line(&UI_Graph7.Graphic[5], "25", UI_Graph_Add, 0, UI_Color_Green, 2,  920+3-9, 540-50+12, 800+3-9, 540-50+12); 
		UI_Draw_Line(&UI_Graph7.Graphic[6], "26", UI_Graph_Add, 0, UI_Color_Green, 2,  980+3-9, 540-50+12, 1100+3-9, 540-50+12); 
	
		UI_PushUp_Graphs(7, &UI_Graph7, Robot_ID_Current);
}

void Sightglass2_static_show(void)
{
		UI_Draw_Line(&UI_Graph2.Graphic[0], "27", UI_Graph_Add, 0, UI_Color_Pink,  5,  948-6, 540-147+15, 952-6, 540-147+15);       //510 950
		UI_Draw_Ellipse(&UI_Graph2.Graphic[1], "28", UI_Graph_Add, 0, UI_Color_Green, 2,  950-6, 540-147+15, 30, 20); 

		UI_PushUp_Graphs(2, &UI_Graph2, Robot_ID_Current);
}

void Sightglass3_static_show(void)
{
	UI_Draw_Line(&UI_Graph5.Graphic[0], "29", UI_Graph_Add, 0, UI_Color_White,  2,  1400, 850, 1400, 850-150);
	UI_Draw_Line(&UI_Graph5.Graphic[1], "30", UI_Graph_Add, 0, UI_Color_Pink,   2,  1400-10, 775, 1400+10, 775); 
	UI_Draw_Int (&UI_Graph5.Graphic[2], "31", UI_Graph_Add, 0, UI_Color_White,  14, 2, 1400+25, 775+8, 0); //0°
	UI_Draw_Int (&UI_Graph5.Graphic[3], "32", UI_Graph_Add, 0, UI_Color_White,  14, 2, 1400+20, 850, 30); //30°
	UI_Draw_Float (&UI_Graph5.Graphic[4], "33", UI_Graph_Add, 0, UI_Color_White,14, 3, 2, 1400+15, 700+10, -30); //-30°
	
	UI_PushUp_Graphs(5, &UI_Graph5, Robot_ID_Current);
}

void show_(void)
{
	UI_Draw_Line(&UI_Graph1.Graphic[0], "100", UI_Graph_Add, 0, UI_Color_Pink,   5,  948+3, 490, 952+3, 490); 
	UI_PushUp_Graphs(1,&UI_Graph1,Robot_ID_Current);
}

void Show_CAP_static(void)
{
	memset(UI_String.String.stringdata,' ',30);
	UI_Draw_String(&UI_String.String, "003" , UI_Graph_Add, 2, UI_Color_Pink, 25,3,5,65,600,"CAP");
	UI_PushUp_String(&UI_String, Robot_ID_Current);
}

void Show_Single_static(void)
{
	memset(UI_String.String.stringdata,' ',30);
	UI_Draw_String(&UI_String.String, "004" , UI_Graph_Add, 2, UI_Color_Pink, 25,6,5,225,600,"Single");
	UI_PushUp_String(&UI_String, Robot_ID_Current);
}

void Show_Bullet_static(void)
{
	memset(UI_String.String.stringdata,' ',30);
	UI_Draw_String(&UI_String.String, "005" , UI_Graph_Add, 2, UI_Color_Pink, 25,6,5,100,740,"Bullet");
	UI_PushUp_String(&UI_String, Robot_ID_Current);
}

void Show_Fire_static(void)
{
	memset(UI_String.String.stringdata,' ',30);
	UI_Draw_String(&UI_String.String, "006" , UI_Graph_Add, 2, UI_Color_Pink, 25,4,5,768,717,"Fire");
	UI_PushUp_String(&UI_String, Robot_ID_Current);
}

void Show_Gyro_static(void)
{
	memset(UI_String.String.stringdata,' ',30);
	UI_Draw_String(&UI_String.String, "007" , UI_Graph_Add, 2, UI_Color_Pink, 25,4,5,1106,717,"Gyro");
	UI_PushUp_String(&UI_String, Robot_ID_Current);
}

void Show_DanCang_static(void)
{
	memset(UI_String.String.stringdata,' ',30);
	UI_Draw_String(&UI_String.String, "008" , UI_Graph_Add, 2, UI_Color_Pink, 25,11,5,907,850,"Aim_Disable");
	UI_PushUp_String(&UI_String, Robot_ID_Current);
}

void Show_DanCang_flash(void)
{
	memset(UI_String.String.stringdata,' ',30);
	if(auto_aim == Enable)	{UI_Draw_String(&UI_String.String, "008" , UI_Graph_Change, 2, UI_Color_Green, 25,10,5,907,850,"Aim_Enable");}
	else if(auto_aim == Disable)	{UI_Draw_String(&UI_String.String, "008" , UI_Graph_Change, 2, UI_Color_Pink, 25,11,5,907,850,"Aim_Disable");}
	UI_PushUp_String(&UI_String, Robot_ID_Current);
}

void Show_Pitch_flash(void)
{
	UI_Draw_Line(&UI_Graph1.Graphic[0], "30", UI_Graph_Change, 0, UI_Color_Cyan, 2,  1400-10, 775+(INS_angle_deg[2]/30)*75, 1400+10, 775+(INS_angle_deg[2]/30)*75); 

	UI_PushUp_Graphs(1, &UI_Graph1, Robot_ID_Current);
}

void Sightglass_flash_show(void)
{
	if(Shift_Fast_Flag)		 
	{
		if(cap_state)  
		{
			UI_Draw_Rectangle(&UI_Graph7.Graphic[0], "11", UI_Graph_Change, 1, UI_Color_Orange, 8,   43, 565+45,   53+102, 565);
		}
		else
			UI_Draw_Rectangle(&UI_Graph7.Graphic[0], "11", UI_Graph_Change, 1, UI_Color_Green, 8,   43, 565+45,   53+102, 565);
	}
	else UI_Draw_Rectangle(&UI_Graph7.Graphic[0], "11", UI_Graph_Change, 1, UI_Color_Green, 0,   43, 565+45,   53+102, 565);
	
	if(Single_Mode) UI_Draw_Rectangle(&UI_Graph7.Graphic[1], "12", UI_Graph_Change, 1, UI_Color_Green, 8,  200, 565+45,  200+185, 565);
	else UI_Draw_Rectangle(&UI_Graph7.Graphic[1], "12", UI_Graph_Change, 1, UI_Color_Green, 0,  200, 565+45,  200+190, 565);

	if(ChassisMode == gyro)UI_Draw_Rectangle(&UI_Graph7.Graphic[2], "13", UI_Graph_Change, 1, UI_Color_Green, 8, 1084, 682+45, 1084+133, 682);
	else UI_Draw_Rectangle(&UI_Graph7.Graphic[2], "13", UI_Graph_Change, 1, UI_Color_Green, 0, 1084, 682+45, 1084+133, 682);
	
	if(shootmode == Prepare ||shootmode == AllFire ||shootmode == SingleFire) UI_Draw_Rectangle(&UI_Graph7.Graphic[3], "14", UI_Graph_Change, 1, UI_Color_Green, 8, 755, 682+45, 755+110, 682);
	else UI_Draw_Rectangle(&UI_Graph7.Graphic[3], "14", UI_Graph_Change, 1, UI_Color_Green, 0,  755, 682+45,  755+110, 682);

	int x = (int)(pm01_od.v_out/100.0f/24.0f*328.0f);
	UI_Draw_Line(&UI_Graph7.Graphic[4], "15", UI_Graph_Change,  0, UI_Color_Yellow, 40,54, 770, 54+x, 770); 
	
	float precent = pm01_od.v_out/100.0f/24.0f*100;
	if(precent>100) precent = 100;
	UI_Draw_Float(&UI_Graph7.Graphic[5], "16", UI_Graph_Change, 0, UI_Color_Green, 	30, 6,   3,  388, 780, precent);
	
	int danwan = HeatControl.Shoot_able;// Projectile_Allowance.projectile_allowance_17mm;
	if(danwan > 1000) danwan = 0;
	
	UI_Draw_Int(&UI_Graph7.Graphic[6], "17", UI_Graph_Change, 0, UI_Color_Orange,	45, 8, 150,  680, danwan);
	//UI_Draw_Int(&UI_Graph7.Graphic[6], "17", UI_Graph_Change, 0, UI_Color_Orange,	45, 8, 150,  680, pm01_od.err_code);	
	UI_PushUp_Graphs(7, &UI_Graph7, Robot_ID_Current);
}

uint16_t this_time_rx_len = 0;
void USART6_IRQHandler_1(void)
{
	if(huart6.Instance->SR & UART_FLAG_RXNE)
	{
			__HAL_UART_CLEAR_PEFLAG(&huart6);
	}
	else if(USART6->SR & UART_FLAG_IDLE)
	{
		static uint16_t this_time_rx_len = 0;

		__HAL_UART_CLEAR_PEFLAG(&huart6);

		if ((hdma_usart6_rx.Instance->CR & DMA_SxCR_CT) == RESET)
		{
				__HAL_DMA_DISABLE(&hdma_usart6_rx);
				this_time_rx_len = REFEREE_USART_RX_BUF_LENGHT - hdma_usart6_rx.Instance->NDTR;
				hdma_usart6_rx.Instance->NDTR = REFEREE_USART_RX_BUF_LENGHT;
				hdma_usart6_rx.Instance->CR |= DMA_SxCR_CT;
				__HAL_DMA_ENABLE(&hdma_usart6_rx);
				fifo_s_puts(&Referee_FIFO, (char*)Referee_Buffer[0], this_time_rx_len);
		}
		else
		{
				__HAL_DMA_DISABLE(&hdma_usart6_rx);
				this_time_rx_len = REFEREE_USART_RX_BUF_LENGHT - hdma_usart6_rx.Instance->NDTR;
				hdma_usart6_rx.Instance->NDTR = REFEREE_USART_RX_BUF_LENGHT;
				DMA1_Stream1->CR &= ~(DMA_SxCR_CT);
				__HAL_DMA_ENABLE(&hdma_usart6_rx);
				fifo_s_puts(&Referee_FIFO, (char*)Referee_Buffer[1], this_time_rx_len);
		}
	}
}

