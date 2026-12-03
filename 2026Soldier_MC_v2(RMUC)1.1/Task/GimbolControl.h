#ifndef __GIMBOL_H
#define __GIMBOL_H

#include "cmsis_os.h"
#include "main.h"
#include "pid.h"

#define yaw_offset 0.04f
#define pitch_offset  0.08f //¸ß+

typedef struct
{
	pid_t Gimbol_PID_Position;
	pid_t Gimbol_PID_Speed;
	
	int16_t Position;
	int16_t Speed;
	float gyro_speed;
	float gyro_angle;
	
	int16_t Motorout;
}Gimbol_6020;

void GimbolControl(void);
void Send_Gimbol6020_Message(void);
void Gimbol_InitArgument(void);
void Gimbol_Stop(void);

extern FeedForward_Typedef FF_P;
extern Gimbol_6020 Gimbol_Motor[2];
extern float YAW,PITCH;

#endif
