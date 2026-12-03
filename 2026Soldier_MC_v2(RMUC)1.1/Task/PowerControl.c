#include "PowerControl.h"
#include "referee.h"
#include "ChassisControl.h"
#include "Modecontrol.h"

#define abs(a) ((a)<0?-(a) : a)

POWERSPEED Power_Speed;
int swit=0;
int16_t limit_chart;

void SuperPowerTask(void const * argument)
{
	PowerControl_Init();
	while (1)
	{
		swit++;
		Speed_Control();
		if(swit%2 == 0) 
		pm01_power_set(temPower,0x00);
//		read_err_Power();//
//		else if(swit%3 == 0) 
//			pm01_voltage_set(2090,1);
//
//		if(swit%2 == 0) 
		read_Power();
//		else if(swit%5 == 0) read_err_Power();
		
		vTaskDelay(10);//绝对延时
	}
}

void Speed_Control(void)
{
	if(switch_is_up(rc_ctrl.rc.s[0])||switch_is_down(rc_ctrl.rc.s[0]))
	{
		Power_Speed.Xtarget=2800;
		Power_Speed.Ytarget=2800;
		Power_Speed.Xgyratespeed=1500;
		Power_Speed.Ygyratespeed=1500;
		Power_Speed.Gyratespeed=2000;
	}
	else if(switch_is_mid(rc_ctrl.rc.s[0]))
	{
		if(!cap_state)
		{
			switch(Robot_Status.chassis_power_limit)
			{
				case 45: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=2500+600;
											Power_Speed.Ytarget=2500+600;
											Power_Speed.Xgyratespeed=2500+600;
											Power_Speed.Ygyratespeed=2500+600;
											Power_Speed.Gyratespeed=2500+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3000+1600;
											Power_Speed.Ytarget=3000+1600;
											Power_Speed.Xgyratespeed=3000+1600;
											Power_Speed.Ygyratespeed=3000+1600;
											Power_Speed.Gyratespeed=3000+1600;
										}limit_chart = 70;break;}
				
				
				case 50: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=2700+600;
											Power_Speed.Ytarget=2700+600;
											Power_Speed.Xgyratespeed=2700+600;
											Power_Speed.Ygyratespeed=2700+600;
											Power_Speed.Gyratespeed=2700+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3200+1600;
											Power_Speed.Ytarget=3200+1600;
											Power_Speed.Xgyratespeed=3200+1600;
											Power_Speed.Ygyratespeed=3200+1600;
											Power_Speed.Gyratespeed=3200+1600;
										}limit_chart = 74;break;}
				
				case 55: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=2900+600;
											Power_Speed.Ytarget=2900+600;
											Power_Speed.Xgyratespeed=2900+600;
											Power_Speed.Ygyratespeed=2900+600;
											Power_Speed.Gyratespeed=2900+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3400+1600;
											Power_Speed.Ytarget=3400+1600;
											Power_Speed.Xgyratespeed=3400+1600;
											Power_Speed.Ygyratespeed=3400+1600;
											Power_Speed.Gyratespeed=3400+1600;
										}limit_chart = 78;break;}
				
				case 60: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=3100+600;
											Power_Speed.Ytarget=3100+600;
											Power_Speed.Xgyratespeed=3100+600;
											Power_Speed.Ygyratespeed=3100+600;
											Power_Speed.Gyratespeed=3100+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3600+1600;
											Power_Speed.Ytarget=3600+1600;
											Power_Speed.Xgyratespeed=3600+1600;
											Power_Speed.Ygyratespeed=3600+1600;
											Power_Speed.Gyratespeed=3600+1600;
										}limit_chart = 82;break; }
				
				case 65: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=3300+600;
											Power_Speed.Ytarget=3300+600;
											Power_Speed.Xgyratespeed=3300+600;
											Power_Speed.Ygyratespeed=3300+600;
											Power_Speed.Gyratespeed=3300+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3800+1600;
											Power_Speed.Ytarget=3800+1600;
											Power_Speed.Xgyratespeed=3800+1600;
											Power_Speed.Ygyratespeed=3800+1600;
											Power_Speed.Gyratespeed=3800+1600;
										}limit_chart = 86;break;}
				
				case 70: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=3500+600;
											Power_Speed.Ytarget=3500+600;
											Power_Speed.Xgyratespeed=3500+600;
											Power_Speed.Ygyratespeed=3500+600;
											Power_Speed.Gyratespeed=3500+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=4000+1600;
											Power_Speed.Ytarget=4000+1600;
											Power_Speed.Xgyratespeed=4000+1600;
											Power_Speed.Ygyratespeed=4000+1600;
											Power_Speed.Gyratespeed=4000+1600;
										}limit_chart = 90;break;}
				case 75: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=3900+600;
											Power_Speed.Ytarget=3900+600;
											Power_Speed.Xgyratespeed=3900+600;
											Power_Speed.Ygyratespeed=3900+600;
											Power_Speed.Gyratespeed=3900+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=4500+1600;
											Power_Speed.Ytarget=4500+1600;
											Power_Speed.Xgyratespeed=4500+1600;
											Power_Speed.Ygyratespeed=4500+1600;
											Power_Speed.Gyratespeed=4500+1600;
										}limit_chart = 94;break;}

				case 80: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=4300+600;
											Power_Speed.Ytarget=4300+600;
											Power_Speed.Xgyratespeed=4300+600;
											Power_Speed.Ygyratespeed=4300+600;
											Power_Speed.Gyratespeed=4300+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=4800+1600;
											Power_Speed.Ytarget=4800+1600;
											Power_Speed.Xgyratespeed=4800+1600;
											Power_Speed.Ygyratespeed=4800+1600;
											Power_Speed.Gyratespeed=4800+1600;
										}limit_chart = 98;break;}

				case 85: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=4700+600;
											Power_Speed.Ytarget=4700+600;
											Power_Speed.Xgyratespeed=4700+600;
											Power_Speed.Ygyratespeed=4700+600;
											Power_Speed.Gyratespeed=4700+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=5200+1600;
											Power_Speed.Ytarget=5200+1600;
											Power_Speed.Xgyratespeed=5200+1600;
											Power_Speed.Ygyratespeed=5200+1600;
											Power_Speed.Gyratespeed=5200+1600;
										}limit_chart = 102;break;}
			
				case 90: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=5100+600;
											Power_Speed.Ytarget=5100+600;
											Power_Speed.Xgyratespeed=5100+600;
											Power_Speed.Ygyratespeed=5100+600;
											Power_Speed.Gyratespeed=5100+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=5600+1600;
											Power_Speed.Ytarget=5600+1600;
											Power_Speed.Xgyratespeed=5600+1600;
											Power_Speed.Ygyratespeed=5600+1600;
											Power_Speed.Gyratespeed=5600+1600;
										}limit_chart = 106;break;}
				
				case 95: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=5600+600;
											Power_Speed.Ytarget=5600+600;
											Power_Speed.Xgyratespeed=5600+600;
											Power_Speed.Ygyratespeed=5600+600;
											Power_Speed.Gyratespeed=5600+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=6100+1600;
											Power_Speed.Ytarget=6100+1600;
											Power_Speed.Xgyratespeed=6100+1600;
											Power_Speed.Ygyratespeed=6100+1600;
											Power_Speed.Gyratespeed=6100+1600;
										}limit_chart = 110;break;}
				
				case 100: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=6100+600;
											Power_Speed.Ytarget=6100+600;
											Power_Speed.Xgyratespeed=6100+600;
											Power_Speed.Ygyratespeed=6100+600;
											Power_Speed.Gyratespeed=6100+600;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=6600+1600;
											Power_Speed.Ytarget=6600+1600;
											Power_Speed.Xgyratespeed=6600+1600;
											Power_Speed.Ygyratespeed=6600+1600;
											Power_Speed.Gyratespeed=6600+1600;
										}limit_chart = 110;break;}
			
				case 110: {
									if(Shift_Fast_Flag==0)
									{
										Power_Speed.Xtarget=6100+600;
										Power_Speed.Ytarget=6100+600;
										Power_Speed.Xgyratespeed=6100+600;
										Power_Speed.Ygyratespeed=6100+600;
										Power_Speed.Gyratespeed=6100+600;
									}
									else if(Shift_Fast_Flag==1)
									{
										Power_Speed.Xtarget=6600+1600;
										Power_Speed.Ytarget=6600+1600;
										Power_Speed.Xgyratespeed=6600+1600;
										Power_Speed.Ygyratespeed=6600+1600;
										Power_Speed.Gyratespeed=6600+1600;
									}limit_chart = 110;break;}
					
				case 120: {
								if(Shift_Fast_Flag==0)
								{
									Power_Speed.Xtarget=6000;
									Power_Speed.Ytarget=6000;
									Power_Speed.Xgyratespeed=6000;
									Power_Speed.Ygyratespeed=6000;
									Power_Speed.Gyratespeed=6000;
								}
								else if(Shift_Fast_Flag==1)
								{
									Power_Speed.Xtarget=6500;
									Power_Speed.Ytarget=6500;
									Power_Speed.Xgyratespeed=6500;
									Power_Speed.Ygyratespeed=6500;
									Power_Speed.Gyratespeed=6500;
								}limit_chart = 110;break;}
			}
		}
		else 
		{
			Power_Speed.Xtarget=7500;
			Power_Speed.Ytarget=7500;
			Power_Speed.Xgyratespeed=7500;
			Power_Speed.Ygyratespeed=7500;
			Power_Speed.Gyratespeed=7500;
		}
	}
}

volatile pm01_od_t pm01_od;
int cap_state=0;

	fp32 input_power = 0;		 //电池输入电源(裁判系统)
	fp32 chassis_max_power = 0;
	fp32 scaled_give_power[4];

void Power_Control(void)
{
	uint16_t max_power_limit = 40;
	fp32 initial_give_power[4]; //PID计算的初始功率
	fp32 initial_total_power = 0;

	fp32 chassis_power = 0.0f; //底盘功率
	fp32 chassis_power_buffer = 0.0f; //底盘缓冲能量

	fp32 toque_coefficient = 1.99688994e-6f; // (20/16384)*(0.3)*(187/3591)/9.55
	fp32 a = 1.453e-07;					 // k2 = 0.3*(187/3591)*(20/16384) * 0.3*(187/3591)*(20/16384) * k
	fp32 k1 = 1.23e-07;					 // k1
	fp32 constant = 4.081f;

//	chassis_power = Power_Heat_Data.; //底盘功率
	chassis_power_buffer = Power_Heat_Data.buffer_energy; //底盘缓冲能量

	pid_calc(&power_buffer_control,chassis_power_buffer,25 ); //控制底盘缓冲能量在20J左右
	max_power_limit = Robot_Status.chassis_power_limit;	
	input_power = max_power_limit - power_buffer_control.pos_out; //输入功率在最大功率下浮动
	chassis_max_power = input_power;

	temPower = (int16_t)input_power * 100;
//	if(temPower> limit_chart * 100) temPower = limit_chart *100;
//	if(temPower > (70 + (Robot_Status.robot_level - 1) *4)*100) temPower = (70 + (Robot_Status.robot_level - 1) *4)*100;
//	pm01_power_set(temPower,0x00);
	if(temPower> 11000) temPower = 11000;

	if (pm01_od.v_out > 1200) //超电输出电压大于12V
	{
		if(cap_state == 0)
		{
			if(Shift_Fast_Flag == 1)
			{
				chassis_max_power = input_power + 50; //略大于最大功率，避免电容器一直充满，提高能量利用率
			}
			else
			{
				chassis_max_power = input_power - 10; //略大于最大功率，避免电容器一直充满，提高能量利用率
			}
		}
		else
		{
			chassis_max_power = input_power + 100;
		}
	}
	
	for (uint8_t i = 0; i < 4; i++) //首先得到所有的初始电机功率和总电机功率
	{
		/*
			初始电机功率 = 发送电流值 * 力矩电流系数 * 转子转速 +
										 k1 * 转子转速的平方 +
										 k2(a) * 发送电流值的平方 + 常数
		*/
		initial_give_power[i] = M3508[i].given_current * toque_coefficient * M3508[i].speed +
														k1 * M3508[i].speed * M3508[i].speed +
														a * M3508[i].given_current * M3508[i].given_current;

		if (initial_give_power[i] < 0) //不包括负功率(瞬态)
		{
//			chassis_max_power += -initial_give_power[i];
		}
		
		else if(initial_give_power[i] >= 0)
		{
			initial_total_power += initial_give_power[i];		
		}
	}

	if (initial_total_power > chassis_max_power ) //确定是否大于最大功率
	{
		
		fp32 power_scale = chassis_max_power / initial_total_power;
		for (uint8_t i = 0; i < 4; i++)
		{
			scaled_give_power[i] = initial_give_power[i] * power_scale; //获得缩放功率
			if (scaled_give_power[i] < 0)
			{
				continue;
			}

			fp32 b = toque_coefficient * M3508[i].speed; //力矩电流系数 * 转子转速
			fp32 c = k1 * M3508[i].speed * M3508[i].speed - scaled_give_power[i] + constant; //k1 * 转子转速的平方 - 缩放功率 + 常数

//			fp64 temp1 = (-b + sqrt(fabs(b * b - 4 * a * c))) / (2 * a); //获得力矩
//			fp64 temp2 = (-b + sqrt(fabs(b * b + 4 * a * c))) / (2 * a); //获得力矩
//			
//			M3508[i].Motorout = M3508[i].given_current > 0 ? temp2:temp1;
		

			
			if ( M3508[i].given_current > 0) //根据原始力矩的方向选择计算公式
			{
				fp64 temp = (-b + sqrt(fabs(b * b - 4 * a * c))) / (2 * a); //获得力矩
				if (temp > 16000)
				{
					 M3508[i].Motorout = 16000; 
				}
				else
					 M3508[i].Motorout = temp;
			}
			else
			{
				fp64 temp = (-b - sqrt(b * b - 4 * a * c)) / (2 * a);
				if (temp < -16000)
				{
					 M3508[i].Motorout = -16000;
				}
				else
					 M3508[i].Motorout = temp;
			}
		}
	}
	else
	{
		for(uint8_t i=0;i<4;i++)
		{
			M3508[i].Motorout = M3508[i].given_current;
		}
	}
}

void pm01_voltage_set( uint16_t new_voltage, uint8_t save_flg )
{
	uint8_t              power_can_send_data[8];


	power_can_send_data[0] = (uint8_t)(new_voltage >> 8   );
	power_can_send_data[1] = (uint8_t)(new_voltage &  0xFF);
	power_can_send_data[2] = 0x00;
	power_can_send_data[3] = (save_flg == 0x01);			


	Can1_TxMessage(0,0x602,0x04,power_can_send_data);
	
}

void pm01_power_set( uint16_t new_power, uint8_t save_flg )
{
	uint8_t              power_can_send_data[8];
	
	
	power_can_send_data[0] = (uint8_t)(new_power >> 8   );
	power_can_send_data[1] = (uint8_t)(new_power &  0xFF);
	power_can_send_data[2] = 0x00;
	power_can_send_data[3] = (save_flg == 0x01);			

	Can1_TxMessage(0,0x601,0x04,power_can_send_data);
}

void read_Power(void)
{
	CAN_TxHeaderTypeDef  power_tx_message;
	uint8_t              power_can_send_data[8];
	uint32_t             send_mail_box;
	power_tx_message.StdId = 0x612;       /* 发送相应的标识符 */
	power_tx_message.IDE   = CAN_ID_STD;     /* 标准帧           */
	power_tx_message.RTR   = CAN_RTR_REMOTE; /* 远程帧           */
	power_tx_message.DLC   = 0x00;
	HAL_CAN_AddTxMessage(&hcan1, &power_tx_message, power_can_send_data, &send_mail_box);
	//Can1_TxMessage(0,0x612,0x08,power_can_send_data);
}

void read_err_Power(void)
{
	CAN_TxHeaderTypeDef  power_tx_message;
	uint8_t              power_can_send_data[8];
	uint32_t             send_mail_box;
	power_tx_message.StdId = 0x610;       /* 发送相应的标识符 */
	power_tx_message.IDE   = CAN_ID_STD;     /* 标准帧           */
	power_tx_message.RTR   = CAN_RTR_REMOTE; /* 远程帧           */
	power_tx_message.DLC   = 0x00;
	HAL_CAN_AddTxMessage(&hcan1, &power_tx_message, power_can_send_data, &send_mail_box);
	//Can1_TxMessage(0,0x612,0x08,power_can_send_data);
}

void PowerControl_Init(void)
{ 
	PID_struct_init(&power_buffer_control,PID_POSITION,HalfCircle,50,100,1.5,0,0);
}																														//  100，5		

pid_t power_buffer_control;
uint16_t temPower = 0;

