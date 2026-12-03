#ifndef __SHOOT_H
#define __SHOOT_H

#include "cmsis_os.h"
#include "main.h"
#include "pid.h"
#include "bsp_can.h"

#define RCFire     -5800  /*此宏定义为遥控控制时的发射速度*/
#define FireSpeed  -5800
#define BopanSpeed  5000
#define BopanSpeed1 5000 
#define limitTime   15
#define ShootCount_MiniTime 50 //连射最小时间间隔

typedef struct 
{
	float  TargetAngle;
	float  singleFireAngleSpeed;
	float  TargetAngle0;

}singleFire_Data;

typedef struct 
{
	int16_t PillObstruct_Time;        //弹丸阻塞时间
	uint16_t ObstructSpeed;           //用来判断电机卡弹的速度值
	uint8_t PillObstruct;             //弹丸阻塞标志
	uint8_t StopContinue;             //堵转电机标志   以后可能会用到
}Reloader_t;

typedef struct 
{
	int16_t Speed;
	int16_t Angle;
	int16_t Motorout;
	pid_t ShootPID;
	Reloader_t Reloader;
	float singleFireAngleSpeed;
}ShootMessage;

typedef struct 
{
	uint32_t ShootCount_LastTime;
	uint32_t HotControl_LastTime;
  uint32_t ShootCount_Time;
	uint32_t HotControl_Time;
	int16_t  ShootCount_Number;
	uint16_t HeatMax17,HeatCool17,Heat;
	float CurHeat17;
	bool Shoot_able;
	uint8_t bullet_num;
	uint16_t Dial_Target;
	
	uint16_t Dial_Speed;
	
}Heat_Control;

void Shoot_InitArgument(void);
void ShootControl(void);
void ShootCount_Cal(void);
void Hot_Control(void);
void SendMessage_Shoot_CAN2(void);

extern ShootMessage ShootMotor[3];
extern Heat_Control HeatControl;
extern pid_t ShootStopPID[3],ShootANGLEPID;
extern float singleFireAngleSpeed;

static bool Shoot_MotorInObstruct(ShootMessage *shootUnit);
void reset(void);

#endif
