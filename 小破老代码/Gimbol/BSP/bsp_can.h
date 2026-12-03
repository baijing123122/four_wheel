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


void CAN1_Config(void);
void CAN2_Config(void);
	
uint8_t Can1_TxMessage(uint8_t ide,uint32_t id,uint8_t len,uint8_t *data);
uint8_t Can2_TxMessage(uint8_t ide,uint32_t id,uint8_t len,uint8_t *data);

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan);
void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan);

extern int16_t FollowAngle;

#endif
