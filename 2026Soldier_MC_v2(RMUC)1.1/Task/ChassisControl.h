#ifndef __CHASSIS_H
#define __CHASSIS_H

#include "cmsis_os.h"
#include "main.h"
#include "pid.h"
#include <math.h>
#include "struct_typedef.h"

#define ZeroAngle_Front 1408
#define ZeroAngle__Behand  5512


typedef struct
{
	int16_t speed;          //电机速度
	int16_t last_ecd;				//上一次电流值
	int16_t ecd;						//电机电流
	float given_current;  //发送电流
	int16_t temperate;      //电机温度
	int16_t angle;
	float   calc_out;
	int16_t Motorout;
	
}M3508_Info;

typedef struct
{
	int16_t vx;
	int16_t vy;
	int16_t vw;
	
}Speed_target;

void ChassisControl(void);
void Chassis_Init(void);
void Mecanum_Control( float x, float y, float r);
void SendMessage_M3508(M3508_Info * M3508_);
float Fabs(float arr);
fp32 limit(float data, float min, float max);
float ramp_control(float ref ,float set,float accel);

extern M3508_Info M3508[4];
extern pid_t Chassis_PID[4];
extern Speed_target speed_target;
extern pid_t FollowPID;
extern int16_t ZeroAngle_Now;


#endif
