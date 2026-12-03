#include "ChassisControl.h"
#include "Modecontrol.h"
#include "PowerControl.h"
#include "bsp_can.h"
#include "bsp_delay.h"
#include "Referee.h"

void ChassisTask(void const * argument)
{
	Chassis_Init();
	while(1)
	{
		ChassisControl();
		SendMessage_M3508(M3508);
		vTaskDelay(6);
	}
}

double Angle;
int LastChange1=0;

void ChassisControl(void)
{
	if(rc_mouse == STOP)  //紧急停车
	{
		M3508[0].Motorout=0;
		M3508[1].Motorout=0;
		M3508[2].Motorout=0;
		M3508[3].Motorout=0;
	}
	else
	{
		if(rc_mouse == RC)  //遥控器模式
		{
			if(ChassisMode == follow) //跟随模式
			{
				if(FollowAngle<ZeroAngle_Now)
				Angle=(8191-ZeroAngle_Now+FollowAngle)/1303.638f; //1302.638 = 8191/2/π
				else
				Angle=(FollowAngle-ZeroAngle_Now)/1303.638f;
				
				speed_target.vx = (sin(Angle)*(-rc_ctrl.rc.ch[0])+cos(Angle)*(-rc_ctrl.rc.ch[1]))*8;
				speed_target.vy = (cos(Angle)*(-rc_ctrl.rc.ch[0])+sin(Angle)*(rc_ctrl.rc.ch[1]))*8;
				speed_target.vw = -pid_calc_Limt(&FollowPID,FollowAngle,ZeroAngle_Front,8191); 
				
				if(rc_ctrl.rc.ch[4]!=0) ChassisMode=gyro;
			}
			
			else if(ChassisMode==gyro)
			{
				if(FollowAngle<ZeroAngle_Now)
				Angle=(8191-ZeroAngle_Now+FollowAngle)/1303.638f; //1302.638 = 8191/2/π
				else
				Angle=(FollowAngle-ZeroAngle_Now)/1303.638f;
				
				speed_target.vx = (cos(Angle)*(-rc_ctrl.rc.ch[1])+sin(Angle)*(-rc_ctrl.rc.ch[0]))*8;
				speed_target.vy = (sin(Angle)*(rc_ctrl.rc.ch[1])+cos(Angle)*(-rc_ctrl.rc.ch[0]))*8;
				speed_target.vw = rc_ctrl.rc.ch[4] * 8;
				
				if(rc_ctrl.rc.ch[4]==0)ChassisMode=follow;
			}
			Mecanum_Control(speed_target.vx, speed_target.vy, speed_target.vw);
			Power_Control();  //功率控制
		}
		
		else if(rc_mouse == MOUSE)  //键鼠模式
		{
			int f1 = 0,f2 = 0;
			
			if(ChassisMode == follow)  //跟随模式
			{
				if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_W) f2=-1;
				if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_S) f2=1;
				if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_A) f1=1;
				if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_D) f1=-1;
				
				if(FollowAngle<ZeroAngle_Now)
				Angle=(8191-ZeroAngle_Now+FollowAngle)/1303.638f;
				else 
				Angle=(FollowAngle-ZeroAngle_Now)/1303.638f;
				
				speed_target.vx = (cos(Angle)*(Power_Speed.Xtarget*f2)+sin(Angle)*(Power_Speed.Ytarget*f1));
				speed_target.vy = -(sin(Angle)*(Power_Speed.Xtarget*f2)+cos(Angle)*(-Power_Speed.Ytarget*f1));
				speed_target.vw = -pid_calc_Limt(&FollowPID,FollowAngle,ZeroAngle_Front,8191);

			}

			else if(ChassisMode == gyro)   //小陀螺模式
			{
				if(FollowAngle<ZeroAngle_Now)
				Angle=(8191-ZeroAngle_Now+FollowAngle)/1303.638f; //1302.638 = 8191/2/π
				else
				Angle=(FollowAngle-ZeroAngle_Now)/1303.638f;				
				
				if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_W) f2=-1;
				if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_S) f2=1;
				if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_A) f1=1;
				if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_D) f1=-1;
					
				if(f1!=0 || f2!=0)
				{
					speed_target.vw = 2000;
				}
				else if(f1==0 || f2==0)
				{
					speed_target.vw = Power_Speed.Gyratespeed;  //旋转的速度
				}
				
				speed_target.vx = (cos(Angle)*(Power_Speed.Xgyratespeed*f2)+sin(Angle)*(Power_Speed.Ygyratespeed*f1));
				speed_target.vy = -(sin(Angle)*(Power_Speed.Xgyratespeed*f2)+cos(Angle)*(-Power_Speed.Ygyratespeed*f1));
			}
			Mecanum_Control(speed_target.vx, speed_target.vy, speed_target.vw);
			Power_Control();  //功率控制
		}
	}
}

void Mecanum_Control( float x, float y, float w)
{
	M3508[0].given_current = pid_calc(&Chassis_PID[0],M3508[0].speed,ramp_control(M3508[0].speed,(-x)-y+w,0.18f));				//(-x)-y+w,0.18f));
	M3508[1].given_current = pid_calc(&Chassis_PID[1],M3508[1].speed,ramp_control(M3508[1].speed,(-x)+y+w,0.18f));        //(-x)+y+w,0.18f));
	M3508[2].given_current = pid_calc(&Chassis_PID[2],M3508[2].speed,ramp_control(M3508[2].speed,x+y+w,0.18f));           //x+y+w,0.18f));
	M3508[3].given_current = pid_calc(&Chassis_PID[3],M3508[3].speed,ramp_control(M3508[3].speed,x-y+w,0.18f));           //x-y+w,0.18f));
}

void Chassis_Init(void)
{
	ZeroAngle_Now = ZeroAngle_Front;
	for(int i=0; i<4; i++)
	{
		PID_struct_init(&Chassis_PID[i],PID_POSITION,HalfCircle,16000,3000,7,0,1);
	}
	PID_struct_init(&FollowPID,PID_POSITION,WholeCircle,4000,3000,8,0,90); //8,0,90
}

void SendMessage_M3508(M3508_Info * M3508_)
{
	uint8_t Data[8];
	Data[0] = M3508_[0].Motorout >> 8;
	Data[1] = M3508_[0].Motorout;
	Data[2] = M3508_[1].Motorout >> 8;
	Data[3] = M3508_[1].Motorout;
	Data[4] = M3508_[2].Motorout >> 8;
	Data[5] = M3508_[2].Motorout;
	Data[6] = M3508_[3].Motorout >> 8;
	Data[7] = M3508_[3].Motorout;
	
	Can2_TxMessage(0,0x200,0x08,Data);
}



/**
  * @brief  数据范围限制
  * @param  输入数据,最小值,最大值
  * @retval 输出数据
  */
fp32 limit(float data, float min, float max)
{
	if (data >= max)
		return max;
	if (data <= min)
		return min;
	return data;
}


float ramp_control(float ref ,float set,float accel)
{
	fp32 ramp = limit(accel,0,1)*(set - ref);
	if(Fabs(ref)>Fabs(set)) return set;
	return ref + ramp;
}

fp32 Fabs(fp32 arr)
{
	if(arr<0) return -arr;
	return arr;
}

M3508_Info M3508[4];
pid_t Chassis_PID[4];
Speed_target speed_target;
pid_t FollowPID;
int32_t ZeroAngle_Now;
