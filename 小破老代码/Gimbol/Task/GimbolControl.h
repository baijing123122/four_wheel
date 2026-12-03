#ifndef __GIMBOL_H
#define __GIMBOL_H

#include "cmsis_os.h"
#include "main.h"
#include "pid.h"

#define yaw_offset 0.015f 
extern float pitch_offset ;

typedef struct
{
	pid_t Gimbol_PID_Position;
	pid_t Gimbol_PID_Speed;
	pid_t aim_PID_speed;
	pid_t aim_PID_pos;
	
	int16_t Position;
	int16_t Speed;
	float gyro_speed;
	float gyro_angle;
	
	int16_t Motorout;
}gimbol_motor;

void GimbolControl(void);
void Send_Gimbol6020_Message(void);
void Gimbol_InitArgument(void);
void Gimbol_Stop(void);

extern FeedForward_Typedef FF_P;
extern gimbol_motor Gimbol_Motor[2];
extern float YAW,PITCH,aim_x,aim_y,aim_z;
extern const float *Gyro;


#endif
