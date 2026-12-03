#ifndef bsp_can_h
#define bsp_can_h

#include "main.h"
#include "pid.h"
#include "can.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "mytype.h"
#include <stdbool.h>

/*DM_4310*/
#define P_MIN_4310 -3.1451926f
#define P_MAX_4310 3.1415926f
#define V_MIN_4310 -30.0f
#define V_MAX_4310 30.0f 
#define KP_MIN_4310 0.0f
#define KP_MAX_4310 500.0f
#define KD_MIN_4310 0.0f
#define KD_MAX_4310 5.0f
#define T_MIN_4310 -10.0f
#define T_MAX_4310 10.0f

typedef struct{
	int id;
	int state;
	int p_int;
	int v_int;
	int t_int;
	int kp_int;
	int kd_int;
	float pos;
	float vel;
	float toq;
	float Kp;
	float Kd;
	float Tmos;
	float Tcoil;
	int last_ecd;
	int ecd;
	int ecd_4340;
	float speed_rpm;
}Motor_Inf;

void CAN1_Config(void);
void CAN2_Config(void);
	
uint8_t Can1_TxMessage(uint8_t ide,uint32_t id,uint8_t len,uint8_t *data);
uint8_t Can2_TxMessage(uint8_t ide,uint32_t id,uint8_t len,uint8_t *data);

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan);

void start_motor(uint16_t id);
int float_to_uint(float x, float x_min, float x_max, int bits);
float uint_to_float(int x_int, float x_min, float x_max, int bits);
void ctrl_motor_4310(uint16_t id, float _pos, float _vel, float _KP, float _KD, float _torq);

extern int16_t FollowAngle;
extern Motor_Inf mtr[1];

#endif
