#include "PowerControl.h"
#include "referee.h"
#include "ChassisControl.h"
#include "Modecontrol.h"

#define abs(a) ((a)<0?-(a) : a)

POWERSPEED Power_Speed;
int swit=0;

void SuperPowerTask(void const * argument)
{
	PowerControl_Init();
	while (1)
	{
		swit++;
		Speed_Control();
		//if(swit%2 == 0)
		pm01_power_set(temPower,0x00);
		//else 
		read_Power();
		//pm01_voltage_set(2090,1);
		vTaskDelay(10);//绝对延时
	}
}

void Speed_Control(void)
{
	if(switch_is_up(rc_ctrl.rc.s[0]) || switch_is_down(rc_ctrl.rc.s[0]))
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
											Power_Speed.Xtarget=2000+1000;
											Power_Speed.Ytarget=2000+1000;
											Power_Speed.Xgyratespeed=1500+1000;
											Power_Speed.Ygyratespeed=1500+1000;
											Power_Speed.Gyratespeed=2000+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=2500+2000;
											Power_Speed.Ytarget=2500+2000;
											Power_Speed.Xgyratespeed=2000+2000;
											Power_Speed.Ygyratespeed=2000+2000;
											Power_Speed.Gyratespeed=2500+2000;
										}break;}
				
				case 50: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=2200+1000;
											Power_Speed.Ytarget=2200+1000;
											Power_Speed.Xgyratespeed=1700+1000;
											Power_Speed.Ygyratespeed=1700+1000;
											Power_Speed.Gyratespeed=2200+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=2700+2000;
											Power_Speed.Ytarget=2700+2000;
											Power_Speed.Xgyratespeed=2200+2000;
											Power_Speed.Ygyratespeed=2200+2000;
											Power_Speed.Gyratespeed=2700+2000;
										}break;}
				
				case 55: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=2400+1000;
											Power_Speed.Ytarget=2400+1000;
											Power_Speed.Xgyratespeed=1900+1000;
											Power_Speed.Ygyratespeed=1900+1000;
											Power_Speed.Gyratespeed=2400+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=2900+2000;
											Power_Speed.Ytarget=2900+2000;
											Power_Speed.Xgyratespeed=2400+2000;
											Power_Speed.Ygyratespeed=2400+2000;
											Power_Speed.Gyratespeed=2900+2000;
										}break;}
				
				case 60: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=2600+1000;
											Power_Speed.Ytarget=2600+1000;
											Power_Speed.Xgyratespeed=2100+1000;
											Power_Speed.Ygyratespeed=2100+1000;
											Power_Speed.Gyratespeed=2600+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3100+2000;
											Power_Speed.Ytarget=3100+2000;
											Power_Speed.Xgyratespeed=2600+2000;
											Power_Speed.Ygyratespeed=2600+2000;
											Power_Speed.Gyratespeed=3100+2000;
										}break;}
				
				case 65: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=2800+1000;
											Power_Speed.Ytarget=2800+1000;
											Power_Speed.Xgyratespeed=2300+1000;
											Power_Speed.Ygyratespeed=2300+1000;
											Power_Speed.Gyratespeed=2800+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3300+2000;
											Power_Speed.Ytarget=3300+2000;
											Power_Speed.Xgyratespeed=2800+2000;
											Power_Speed.Ygyratespeed=2800+2000;
											Power_Speed.Gyratespeed=3300+2000;
										}break;}
				
				case 70: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=3000+1000;
											Power_Speed.Ytarget=3000+1000;
											Power_Speed.Xgyratespeed=2500+1000;
											Power_Speed.Ygyratespeed=2500+1000;
											Power_Speed.Gyratespeed=3000+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3500+2000;
											Power_Speed.Ytarget=3500+2000;
											Power_Speed.Xgyratespeed=3000+2000;
											Power_Speed.Ygyratespeed=3000+2000;
											Power_Speed.Gyratespeed=3500+2000;
										}break;}
				
				case 75: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=3200+1000;
											Power_Speed.Ytarget=3200+1000;
											Power_Speed.Xgyratespeed=2700+1000;
											Power_Speed.Ygyratespeed=2700+1000;
											Power_Speed.Gyratespeed=3200+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3700+2000;
											Power_Speed.Ytarget=3700+2000;
											Power_Speed.Xgyratespeed=3200+2000;
											Power_Speed.Ygyratespeed=3200+2000;
											Power_Speed.Gyratespeed=3700+2000;
										}break;}

				case 80: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=3400+1000;
											Power_Speed.Ytarget=3400+1000;
											Power_Speed.Xgyratespeed=2900+1000;
											Power_Speed.Ygyratespeed=2900+1000;
											Power_Speed.Gyratespeed=3400+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=3900+2000;
											Power_Speed.Ytarget=3900+2000;
											Power_Speed.Xgyratespeed=3400+2000;
											Power_Speed.Ygyratespeed=3400+2000;
											Power_Speed.Gyratespeed=3900+2000;
										}break;}

				case 85: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=3600+1000;
											Power_Speed.Ytarget=3600+1000;
											Power_Speed.Xgyratespeed=3100+1000;
											Power_Speed.Ygyratespeed=3100+1000;
											Power_Speed.Gyratespeed=3600+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=4100+2000;
											Power_Speed.Ytarget=4100+2000;
											Power_Speed.Xgyratespeed=3600+2000;
											Power_Speed.Ygyratespeed=3600+2000;
											Power_Speed.Gyratespeed=4100+2000;
										}break;}
			
				case 90: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=4000+1000;
											Power_Speed.Ytarget=4000+1000+1000;
											Power_Speed.Xgyratespeed=3500+1000;
											Power_Speed.Ygyratespeed=3500+1000;
											Power_Speed.Gyratespeed=4000+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=4500+2000;
											Power_Speed.Ytarget=4500+2000;
											Power_Speed.Xgyratespeed=4000+2000;
											Power_Speed.Ygyratespeed=4000+2000;
											Power_Speed.Gyratespeed=4500+2000;
										}break;}
				
				case 95: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=4200+1000;
											Power_Speed.Ytarget=4200+1000;
											Power_Speed.Xgyratespeed=3700+1000;
											Power_Speed.Ygyratespeed=3700+1000;
											Power_Speed.Gyratespeed=4200+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=4700+2000;
											Power_Speed.Ytarget=4700+2000;
											Power_Speed.Xgyratespeed=4200+2000;
											Power_Speed.Ygyratespeed=4200+2000;
											Power_Speed.Gyratespeed=4700+2000;
										}break;}
				
				case 100: {
										if(Shift_Fast_Flag==0)
										{
											Power_Speed.Xtarget=4700+1000;
											Power_Speed.Ytarget=4700+1000;
											Power_Speed.Xgyratespeed=4200+1000;
											Power_Speed.Ygyratespeed=4200+1000;
											Power_Speed.Gyratespeed=4700+1000;
										}
										else if(Shift_Fast_Flag==1)
										{
											Power_Speed.Xtarget=5200+2000;
											Power_Speed.Ytarget=5200+2000;
											Power_Speed.Xgyratespeed=4700+2000;
											Power_Speed.Ygyratespeed=4700+2000;
											Power_Speed.Gyratespeed=5200+2000;
										}break;}
			
				case 110: {
									if(Shift_Fast_Flag==0)
									{
										Power_Speed.Xtarget=5200+1000;
										Power_Speed.Ytarget=5200+1000;
										Power_Speed.Xgyratespeed=4700+1000;
										Power_Speed.Ygyratespeed=4700+1000;
										Power_Speed.Gyratespeed=5200+1000;
									}
									else if(Shift_Fast_Flag==1)
									{
										Power_Speed.Xtarget=5700+2000;
										Power_Speed.Ytarget=5700+2000;
										Power_Speed.Xgyratespeed=5200+2000;
										Power_Speed.Ygyratespeed=5200+2000;
										Power_Speed.Gyratespeed=5700+2000;
									}break;}
					
				case 120: {
								if(Shift_Fast_Flag==0)
								{
									Power_Speed.Xtarget=5200+1000;
									Power_Speed.Ytarget=5200+1000;
									Power_Speed.Xgyratespeed=4700+1000;
									Power_Speed.Ygyratespeed=4700+1000;
									Power_Speed.Gyratespeed=5200+1000;
								}
								else if(Shift_Fast_Flag==1)
								{
									Power_Speed.Xtarget=5700+2000;
									Power_Speed.Ytarget=5700+2000;
									Power_Speed.Xgyratespeed=5200+2000;
									Power_Speed.Ygyratespeed=5200+2000;
									Power_Speed.Gyratespeed=5700+2000;
								}break;}
			}
		}
		else 
		{
			Power_Speed.Xtarget=9000;
			Power_Speed.Ytarget=9000;
			Power_Speed.Xgyratespeed=9000;
			Power_Speed.Ygyratespeed=9000;
			Power_Speed.Gyratespeed=9000;
		}
	}
}

volatile pm01_od_t pm01_od;
int cap_state=0;
uint16_t temPower;

//void Power_Control(void)
//{
//	uint16_t max_power_limit = 40;
//	fp32 chassis_max_power = 0;
//	fp32 input_power = 0;		 //电池输入电源(裁判系统)
//	fp32 initial_give_power[4]; //PID计算的初始功率
//	fp32 initial_total_power = 0;
//	fp32 scaled_give_power[4];

//  fp32 chassis_power = 0.0f; //底盘功率
//	fp32 chassis_power_buffer = 0.0f; //底盘缓冲能量

//	fp32 toque_coefficient = 1.99688994e-6f;// 2.73904964e-6f// (20/16384)*(0.3)*(187/3591)/9.55
//	fp32 a = 1.453e-07;					 // k2 = 0.3*(187/3591)*(20/16384) * 0.3*(187/3591)*(20/16384) * k
//	fp32 k1 = 1.23e-07;					 // k1
//	fp32 constant = 4.081f;

//  chassis_power = Power_Heat_Data.chassis_power; //底盘功率
//	chassis_power_buffer = Power_Heat_Data.buffer_energy; //底盘缓冲能量

//	pid_calc(&power_buffer_control,20,0);//	pid_calc(&power_buffer_control,chassis_power_buffer,20); //控制底盘缓冲能量在20J左右
//	max_power_limit = Robot_Status.chassis_power_limit;	
//	input_power = max_power_limit - power_buffer_control.pos_out; //输入功率在最大功率下浮动
//	chassis_max_power = input_power;

//	temPower = (int16_t)input_power * 100;
//	if(temPower>11500) temPower = 11500;
////	pm01_power_set(temPower,0x00);

//	if (pm01_od.v_out > 1080) //超电电压大于12V
//	{
//		if(cap_state == 0)
//		{
//			if(Shift_Fast_Flag == 1)
//			{
//				chassis_max_power = input_power + 50; //略大于最大功率，避免电容器一直充满，提高能量利用率
//			}
//			else
//			{
//				chassis_max_power = input_power - 10; //略大于最大功率，避免电容器一直充满，提高能量利用率
//			}
//		}
//		else
//		{
//			chassis_max_power = input_power + 180;
//		}
//	}
//	else //超电电压小于12V，停止使用超电
//	{
//		Shift_Fast_Flag = 0;
//		cap_state=0;
//		chassis_max_power = input_power;
//	}
//	
//	for (uint8_t i = 0; i < 4; i++) //首先得到所有的初始电机功率和总电机功率
//	{
//		/*
//			初始电机功率 = 发送电流值 * 力矩电流系数 * 转子转速 +
//										 k1 * 转子转速的平方 +
//										 k2(a) * 发送电流值的平方 + 常数
//		*/
//		initial_give_power[i] = M3508[i].given_current * toque_coefficient * M3508[i].speed +
//														k1 * M3508[i].speed * M3508[i].speed +
//														a * M3508[i].given_current * M3508[i].given_current;

//		if (initial_give_power < 0) //不包括负功率(瞬态)
//			continue;
//		initial_total_power += initial_give_power[i];
//	}

//	if (initial_total_power > chassis_max_power) //确定是否大于最大功率
//	{
//		fp32 power_scale = chassis_max_power / initial_total_power;
//		for (uint8_t i = 0; i < 4; i++)
//		{
//			scaled_give_power[i] = initial_give_power[i] * power_scale; //获得缩放功率
//			if (scaled_give_power[i] < 0)
//			{
//				continue;
//			}

//			fp32 b = toque_coefficient * M3508[i].speed; //力矩电流系数 * 转子转速
//			fp32 c = k1 * M3508[i].speed * M3508[i].speed - scaled_give_power[i] + constant; //k1 * 转子转速的平方 - 缩放功率 + 常数

//			if ( M3508[i].given_current > 0) //根据原始力矩的方向选择计算公式
//			{
//				fp64 temp = (-b + sqrt(b * b - 4 * a * c)) / (2 * a); //获得力矩
//				if (temp > 16000)
//				{
//					 M3508[i].Motorout = 16000; 
//				}
//				else
//					 M3508[i].Motorout = temp;
//			}
//			else
//			{
//				fp64 temp = (-b - sqrt(b * b - 4 * a * c)) / (2 * a);
//				if (temp < -16000)
//				{
//					 M3508[i].Motorout = -16000;
//				}
//				else
//					 M3508[i].Motorout = temp;
//			}
//		}
//	}
//	else
//	{
//		for(uint8_t i=0;i<4;i++)
//		{
//			M3508[i].Motorout = M3508[i].given_current;
//		}
//	}
//}

float max_power = 50;
float end[4];
float item;
double end_look_initial = 0;
float initial[4];
float end_initial[4];
float max_negative_power = 70;

float positive_power[4] = {0};  
float total_positive_power = 0; 
float negative_power[4] = {0}; 

float A;
float B;
float C;
float discriminant;	
float sqrt_discriminant;
float x1;
float x2;

	float toque_coefficient = 1.99688994e-6f; // (20/16384)*(0.3)*(187/3591)/9.55
	float a = 1.453e-07;					 // k2 = 0.3*(187/3591)*(20/16384) * 0.3*(187/3591)*(20/16384) * k
	float k1 = 1.23e-07;					 // k1
	float constant = 4.081f; 
	//constant为静态电流值（应该是电调消耗的功率）

uint16_t cc = 0,bb = 0,dd = 0;

void Power_Control(void)
{
	cc=3;
	//计算初始功率
for(uint8_t i = 0; i < 4; i++)
{
    initial[i] = M3508[i].given_current * toque_coefficient * M3508[i].speed +
                 k1 * M3508[i].speed * M3508[i].speed +
                 a * M3508[i].given_current * M3508[i].given_current + constant;
    
    if(initial[i] > 0)
    {
        positive_power[i] = initial[i]; 
        negative_power[i] = 0;
    }
    else
    {
        positive_power[i] = 0;
        negative_power[i] = initial[i];
				initial[i] = 0;
    }
}
 total_positive_power = initial[0] + initial[1] + initial[2] + initial[3];

	//判断初始功率是否超出设定的功率阈值
if(total_positive_power > max_power)
{
	bb=3;
    float item = max_power / total_positive_power;  
    
    for(uint8_t i = 0; i < 4; i++)
    {
        if(positive_power[i] > 0)
        {
            end[i] = positive_power[i] * item;
            
            A = a;
            B = toque_coefficient * M3508[i].speed;
            C = k1 * M3508[i].speed * M3508[i].speed + constant - end[i];
            
            discriminant = B * B - 4 * A * C;
            if(discriminant < 0)
            {
                M3508[i].Motorout = 0;  
            }
            else
            {
                sqrt_discriminant = sqrtf(discriminant);
                x1 = (-B + sqrt_discriminant) / (2 * A);
                x2 = (-B - sqrt_discriminant) / (2 * A);
                
							M3508[i].Motorout = (M3508[i].given_current >= 0) ? x1 : x2;
            }
        }
        else
        {
            if(negative_power[i] < -max_negative_power)  // max_negative_power为负功率阈值
            {
                M3508[i].Motorout = M3508[i].given_current * 0;  
            }
            else
            {
                M3508[i].Motorout = M3508[i].given_current;
            }
        }
    }
}
else
{
	dd = 3;
    for(uint8_t i = 0; i < 4; i++)
    {
        M3508[i].Motorout = M3508[i].given_current;
    }
}
	//如果在超过功率阈值后，在限制完功率后
	//因为given_current是根据目标值pid控制得出的计算目标电流值
	//但在限制完功率后发送的是Motorout电流值
	//所以限制功率时不能通过total_power反应当前功率
	//所以在限制功率后重新定义了一个变量end_look_initial重新反应限制后的功率
	for(uint8_t i = 0;i < 4;i++)
	{
		end_initial[i] = M3508[i].Motorout * toque_coefficient * M3508[i].speed +
														k1 * M3508[i].speed * M3508[i].speed +
														a * M3508[i].Motorout * M3508[i].Motorout + constant;	
	}
	end_look_initial = end_initial[0] + end_initial[1] + end_initial[2] + end_initial[3];

}


void pm01_voltage_set( uint16_t new_voltage, uint8_t save_flg )
{
	uint8_t              power_can_send_data[8];


	power_can_send_data[0] = (uint8_t)(new_voltage >> 8   );
	power_can_send_data[1] = (uint8_t)(new_voltage &  0xFF);
	power_can_send_data[2] = 0x00;
	power_can_send_data[3] = (save_flg == 0x01);			


	Can2_TxMessage(0,0x602,0x04,power_can_send_data);
	
}

void pm01_power_set( uint16_t new_power, uint8_t save_flg )
{
	uint8_t              power_can_send_data[8];
	
	
	power_can_send_data[0] = (uint8_t)(new_power >> 8   );
	power_can_send_data[1] = (uint8_t)(new_power &  0xFF);
	power_can_send_data[2] = 0x00;
	power_can_send_data[3] = (save_flg == 0x01);			

	Can2_TxMessage(0,0x601,0x04,power_can_send_data);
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
	HAL_CAN_AddTxMessage(&hcan2, &power_tx_message, power_can_send_data, &send_mail_box);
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
	HAL_CAN_AddTxMessage(&hcan2, &power_tx_message, power_can_send_data, &send_mail_box);
	//Can1_TxMessage(0,0x612,0x08,power_can_send_data);
}

void PowerControl_Init(void)
{
	PID_struct_init(&power_buffer_control,PID_POSITION,HalfCircle,100,100,5,0,0);
}

pid_t power_buffer_control;


