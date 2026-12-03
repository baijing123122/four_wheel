#include "ShootControl.h"
#include "pos_angle.h"
#include "ModeControl.h"
#include "bsp_can.h"
#include "referee.h"
#include "tim.h"
#include "Usb_Task.h"

void ShootTask(void const * argument)
{
	Shoot_InitArgument();
	while(1)
	{
		ShootControl();
		ShootCount_Cal();
		Hot_Control();
		SendMessage_Shoot_CAN2();
		vTaskDelay(5);
	}
}

uint16_t Sum,Now;

void Shoot_InitArgument(void)
{
	PID_struct_init(&ShootANGLEPID,PID_POSITION,HalfCircle,3000,3000,5,0,0);           //拨盘位置
	PID_struct_init(&ShootMotor[2].ShootPID,PID_POSITION,HalfCircle,16000,16000,7,0,4);  //拨盘速度
	
	PID_struct_init(&ShootMotor[0].ShootPID,PID_POSITION,HalfCircle,16000,16000,5.5,0.00005,0);
	PID_struct_init(&ShootMotor[1].ShootPID,PID_POSITION,HalfCircle,16000,16000,5.5,0,0);
	
	PID_struct_init(&ShootStopPID[0],PID_POSITION,HalfCircle,16000,16000,1,0,0);
	PID_struct_init(&ShootStopPID[1],PID_POSITION,HalfCircle,16000,16000,1,0,0);
	PID_struct_init(&ShootStopPID[2],PID_POSITION,HalfCircle,16000,16000,3,0,0);
	
	Now =(uint16_t) Power_Heat_Data.shooter_17mm_barrel_heat / 10.0f;
	Sum = (uint16_t)Robot_Status.shooter_barrel_heat_limit / 10.0f;
	
	ShootMotor[2].Reloader.ObstructSpeed = 1000;  //初始化电机卡弹扭矩下限(电机卡弹的速度值)
	ShootMotor[2].Reloader.PillObstruct = 0;
}


void ShootControl(void)
{
	if(rc_mouse==STOP)
	{
		ANGLE[1].POS_ABS = 0;
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1320);
		ShootMotor[0].Motorout = pid_calc(&ShootStopPID[0],ShootMotor[0].Speed,0);
		ShootMotor[1].Motorout = pid_calc(&ShootStopPID[1],ShootMotor[1].Speed,0);
		ShootMotor[2].Motorout = pid_calc(&ShootStopPID[2],ShootMotor[2].Speed,0);
	}
	else if(rc_mouse==RC)
	{
//		HeatControl.Shoot_able = 1;
//		Hot_Control();
		if(shootmode==Stop)//停止
		{
			ANGLE[1].POS_ABS = 0;
			__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1320);
			ShootMotor[0].Motorout = pid_calc(&ShootStopPID[0],ShootMotor[0].Speed,0);
			ShootMotor[1].Motorout = pid_calc(&ShootStopPID[1],ShootMotor[1].Speed,0);
			ShootMotor[2].Motorout = pid_calc(&ShootStopPID[2],ShootMotor[2].Speed,0);
		}
		else
		{
//			if(HeatControl.Shoot_able || must_fire)
//			{
				if(shootmode==Prepare1)
				{
					ANGLE[1].POS_ABS = 0;
					__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,300);
					ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-RCFire);
					ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,RCFire);
					ShootMotor[2].Motorout = pid_calc(&ShootStopPID[2],ShootMotor[2].Speed,0);
				}
				else if(shootmode==SingleFire)
				{
					ANGLE[1].MARK = ANGLE[1].POS_ABS - ANGLE[1].First_POS_ABS;
					singleFireAngleSpeed	=	pid_calc(&ShootANGLEPID,ANGLE[1].MARK,1620); 	
					ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-FireSpeed);
					ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,FireSpeed);
					ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,singleFireAngleSpeed);
				}
				else if(shootmode==AllFire1)
				{
					__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,300);
					/*-------  卡弹检测   -----*/
					if (Shoot_MotorInObstruct(&ShootMotor[2])) //扭矩超过卡弹扭矩  传入的是拨盘电机的数据
					{
						ShootMotor[2].Reloader.PillObstruct_Time++; //计算已卡弹的时间
						if(ShootMotor[2].Reloader.PillObstruct_Time > limitTime)  //累加的时间 > 限制的时间
						{
							if(!ShootMotor[2].Reloader.PillObstruct)  //弹丸阻塞标志为0时进入
							{
								ANGLE[1].POS_ABS=0;  //绝对位置清零
							}
							ShootMotor[2].Reloader.PillObstruct = 1;  //激活卡弹标志位，下一次开始反转
						}
					}
					else  //扭矩小于卡弹扭矩  拨盘正常旋转  减去卡弹的时间
					{
						 if (ShootMotor[2].Reloader.PillObstruct_Time >= 0)  //已卡弹的时间 >= 0
						 {
							 ShootMotor[2].Reloader.PillObstruct_Time -= 10;  //每次-10
						 }
						 else  //已卡弹的时间 < 0
						 {
							 ShootMotor[2].Reloader.PillObstruct_Time = 0;  //卡弹时间变为0
						 }
					}
//					ShootMotor[2].Reloader.PillObstruct = 0;
					if(ShootMotor[2].Reloader.PillObstruct)  //如果卡弹标志位为1 (已经卡弹)
					{
						static int flag1 = 0;
						if(flag1 < 5)
						{
							ShootMotor[0].Motorout=pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-RCFire);  //摩擦轮正常转
							ShootMotor[1].Motorout=pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,RCFire);
							ShootMotor[2].Motorout=0;  //拨盘不转
							flag1++;  //时间累加
						}
						
						else //flag累加 >= 50  拨盘反转
						{
							ShootMotor[0].Motorout=pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-RCFire);  //摩擦轮正常转
							ShootMotor[1].Motorout=pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,RCFire);
							
							ANGLE[1].MARK=ANGLE[1].POS_ABS-ANGLE[1].First_POS_ABS;
							ShootMotor[2].singleFireAngleSpeed=pid_calc(&ShootANGLEPID,ANGLE[1].MARK,-600); 	//位置环 1620
							ShootMotor[2].Motorout=pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,ShootMotor[2].singleFireAngleSpeed);		//速度环  singleFireAngleSpeed与正常转的值不同(取了相反数)
							
							if(ANGLE[1].MARK>580) 	//反拨任务完成自动复位
							{
								reset();
								flag1=0;
							}
							flag1++;
							if(flag1 > 10)  //回拨超时自动复位
							{
								reset();
								flag1=0;
							}
						}
					}
					else
					{
						ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-RCFire);
						ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,RCFire);
						if(auto_aim==Enable)
						{
							if(suggest_fire) 
								ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,BopanSpeed1);
							else ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,0);
						}
						else ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,BopanSpeed1);
					}
				}
//			}
//			else
//			{
//				ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-RCFire);
//				ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,RCFire);
//				ShootMotor[2].Motorout = pid_calc(&ShootStopPID[2],ShootMotor[2].Speed,0);
//			}
		}
	}
	else if(rc_mouse==MOUSE)
	{
		
		if(shootmode==Stop)//停止
		{
			ANGLE[1].POS_ABS = 0;
			ShootMotor[0].Motorout = pid_calc(&ShootStopPID[0],ShootMotor[0].Speed,0);
			ShootMotor[1].Motorout = pid_calc(&ShootStopPID[1],ShootMotor[1].Speed,0);
			ShootMotor[2].Motorout = pid_calc(&ShootStopPID[2],ShootMotor[2].Speed,0);
		}
		else
		{
			HeatControl.Shoot_able = 1;
			Hot_Control();

			if(HeatControl.Shoot_able || must_fire)
			{
				if(shootmode==Prepare)
				{
					ANGLE[1].POS_ABS=0;
					ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-FireSpeed);
					ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,FireSpeed);
					ShootMotor[2].Motorout = pid_calc(&ShootStopPID[2],ShootMotor[2].Speed,0);
				}
				else if(shootmode==AllFire)
				{
					/*-------  卡弹检测   -----*/
					if (Shoot_MotorInObstruct(&ShootMotor[2])) //扭矩超过卡弹扭矩  传入的是拨盘电机的数据
					{
						ShootMotor[2].Reloader.PillObstruct_Time++; //计算已卡弹的时间
						if(ShootMotor[2].Reloader.PillObstruct_Time > limitTime)  //累加的时间 > 限制的时间
						{
							if(!ShootMotor[2].Reloader.PillObstruct)  //弹丸阻塞标志为0时进入
							{
								ANGLE[1].POS_ABS=0;  //绝对位置清零
							}
							ShootMotor[2].Reloader.PillObstruct = 1;  //激活卡弹标志位，下一次开始反转
						}
					}
					else  //扭矩小于卡弹扭矩  拨盘正常旋转  减去卡弹的时间
					{
						 if (ShootMotor[2].Reloader.PillObstruct_Time >= 0)  //已卡弹的时间 >= 0
						 {
							 ShootMotor[2].Reloader.PillObstruct_Time -= 10;  //每次-10
						 }
						 else  //已卡弹的时间 < 0
						 {
							 ShootMotor[2].Reloader.PillObstruct_Time = 0;  //卡弹时间变为0
						 }
					}
					
					if(ShootMotor[2].Reloader.PillObstruct)  //如果卡弹标志位为1 (已经卡弹)
					{
						static int flag = 0;
						if(flag < 5)
						{
							ShootMotor[0].Motorout=pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-FireSpeed);  //摩擦轮正常转
							ShootMotor[1].Motorout=pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,FireSpeed);
							ShootMotor[2].Motorout=0;  //拨盘不转
							flag++;  //时间累加
						}
						
						else //flag累加 >= 50  拨盘反转
						{
							ShootMotor[0].Motorout=pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-FireSpeed);  //摩擦轮正常转
							ShootMotor[1].Motorout=pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,FireSpeed);
							
							ANGLE[1].MARK=ANGLE[1].POS_ABS-ANGLE[1].First_POS_ABS;
							ShootMotor[2].singleFireAngleSpeed=pid_calc(&ShootANGLEPID,ANGLE[1].MARK,-600); 	//位置环 1620
							ShootMotor[2].Motorout=pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,ShootMotor[2].singleFireAngleSpeed);		//速度环  singleFireAngleSpeed与正常转的值不同(取了相反数)
							
							if(ANGLE[1].MARK>580) 	//反拨任务完成自动复位
							{
								reset();
								flag=0;
							}
							flag++;
							if(flag>10)  //回拨超时自动复位
							{
								reset();
								flag=0;
							}
						}
					}
					else
					{
						ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-FireSpeed);
						ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,FireSpeed);
						if(auto_aim==Enable)
						{
							if(suggest_fire) 
								ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,HeatControl.Dial_Target);
							else ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,0);
						}
						else ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,HeatControl.Dial_Target);
					}
				}
				else if(shootmode==SingleFire)
				{
					ANGLE[1].MARK = ANGLE[1].POS_ABS - ANGLE[1].First_POS_ABS;
					singleFireAngleSpeed	=	pid_calc(&ShootANGLEPID,ANGLE[1].MARK,1620); 	
					ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-FireSpeed);
					ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,FireSpeed);
					ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,singleFireAngleSpeed);
				}
				else if(shootmode==BurstFire)
				{
					ANGLE[1].MARK = ANGLE[1].POS_ABS - ANGLE[1].First_POS_ABS;
					singleFireAngleSpeed	=	pid_calc(&ShootANGLEPID,ANGLE[1].MARK,-4800*3); 	
					ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-FireSpeed);
					ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,FireSpeed);
					ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,singleFireAngleSpeed);
				}
			}
			else
			{
				ShootMotor[0].Motorout = pid_calc(&ShootMotor[0].ShootPID,ShootMotor[0].Speed,-FireSpeed);
				ShootMotor[1].Motorout = pid_calc(&ShootMotor[1].ShootPID,ShootMotor[1].Speed,FireSpeed);
				ShootMotor[2].Motorout = pid_calc(&ShootMotor[2].ShootPID,ShootMotor[2].Speed,0);
			}
		}
	}
}


void SendMessage_Shoot_CAN2(void)
{
	uint8_t Data[8];
	Data[0] = ShootMotor[2].Motorout >> 8;
  Data[1] = ShootMotor[2].Motorout;
	Data[2] = ShootMotor[0].Motorout >> 8;
	Data[3] = ShootMotor[0].Motorout;
	Data[4] = ShootMotor[1].Motorout >> 8;
	Data[5] = ShootMotor[1].Motorout;
  Can2_TxMessage(0,0x200,0x08,Data);
}

void reset(void)
{
	ANGLE[1].MARK=0;
	ANGLE[1].POS_ABS=0;
	ShootMotor[2].Reloader.PillObstruct = 0;  //卡弹标志位清零
	ShootMotor[2].Reloader.PillObstruct_Time = 0;  //弹丸阻塞时间清零
}

static bool Shoot_MotorInObstruct(ShootMessage *shootUnit)  //射击电机是否阻塞
{
  return abs(shootUnit->Speed) < shootUnit->Reloader.ObstructSpeed;   //电机转速的绝对值 < 用来判断电机卡弹的速度值
}

int ShootCount_Number = 0;//射击的总子弹数
void ShootCount_Cal(void)
{
	HeatControl.ShootCount_Time = HAL_GetTick();
	
	if(abs(ShootMotor[2].ShootPID.err[2])>80.0f && abs(ShootMotor[2].ShootPID.err[2]<750.0f) && ShootMotor[1].Speed < -5500)
	{
		if(HeatControl.ShootCount_Time - HeatControl.ShootCount_LastTime >= ShootCount_MiniTime)
		{
			HeatControl.ShootCount_LastTime = HAL_GetTick();
			HeatControl.ShootCount_Number++;
			ShootCount_Number++;
		}
	}
}


const uint16_t BulletHeat17 = 10;
float HeatControlThreshold = 0.95f;   	//开启j
//热量控制的阈值
void Hot_Control(void)
{
	HeatControl.HeatMax17 = Robot_Status.shooter_barrel_heat_limit ;  //判断能否打蛋的最大热量，保留一个子弹
	HeatControl.HeatCool17 = Robot_Status.shooter_barrel_cooling_value;             //当前热量检测的冷却值
	HeatControl.Heat = Power_Heat_Data.shooter_17mm_barrel_heat;
	
	HeatControl.bullet_num = (HeatControl.HeatMax17 - HeatControl.Heat) / 10.0f;
	
	if(HeatControl.bullet_num >= 10)
	{
		HeatControl.Dial_Target = BopanSpeed;
	}
	
	else if (HeatControl.bullet_num < 10)
	{
		HeatControl.Dial_Target = BopanSpeed * ((float)(HeatControl.bullet_num - 1 )/9.0f);
		
		if (HeatControl.Dial_Target <= 0)  HeatControl.Dial_Target = 0;
	}
	
	
//	HeatControl.CurHeat17 += HeatControl.ShootCount_Number * BulletHeat17;
//	HeatControl.ShootCount_Number = 0;  //当前子弹处理完毕
//	HeatControl.CurHeat17 = HeatControl.CurHeat17 - HeatControl.HeatCool17*(HeatControl.HotControl_Time - HeatControl.HotControl_LastTime)/1000.0f;
//	if(HeatControl.CurHeat17<0) HeatControl.CurHeat17=0;
//	HeatControl.HotControl_LastTime = HeatControl.HotControl_Time;
//	
//	if(HeatControl.CurHeat17 < HeatControlThreshold*HeatControl.HeatMax17)
//	{
//		HeatControl.Shoot_able = 1;
//	}
//	else
//	{
//		HeatControl.Shoot_able = 0;
//	}
}

Heat_Control HeatControl;
ShootMessage ShootMotor[3];
pid_t ShootStopPID[3],ShootANGLEPID;
float singleFireAngleSpeed;

