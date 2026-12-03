#include "bsp_can.h"
#include "GimbolControl.h"
#include "ShootControl.h"
#include "pos_angle.h"
#include "board_can.h"

#define motor_measure_M3508(ptr, data)																	\
    {																																		\
        (ptr)->last_ecd = (ptr)->ecd;																		\
        (ptr)->angle = (uint16_t)((data)[0] << 8 | (data)[1]);						\
        (ptr)->speed = (uint16_t)((data)[2] << 8 | (data)[3]);					\
        (ptr)->ecd = (uint16_t)((data)[4] << 8 | (data)[5]);	\
        (ptr)->temperate = (data)[6];																		\
    }

#define motor_measure_MG4010(ptr, data)																	\
    {																																		\
        (ptr)->last_ecd = (ptr)->ecd;																		\
        (ptr)->ecd = (uint16_t)((data)[7] << 8 | (data)[6]);						\
        (ptr)->speed = (int16_t)((data)[5] << 8 | (data)[4]);					\
        (ptr)->given_current = (int16_t)((data)[3] << 8 | (data)[2]);	\
        (ptr)->temperate = (data)[1];																		\
    }


void CAN1_Config(void)
{
	CAN_FilterTypeDef CAN_FilterType;
	CAN_FilterType.FilterBank=0; //过滤器0 这里可设0-13
	CAN_FilterType.FilterIdHigh=0x0000;//设置过滤器ID高16位
	CAN_FilterType.FilterIdLow=0x0000;//设置过滤器ID低16位
	CAN_FilterType.FilterMaskIdHigh=0x0000;//设置过滤器掩码高16位
	CAN_FilterType.FilterMaskIdLow=0x0000;//设置过滤器掩码低16位
	CAN_FilterType.FilterFIFOAssignment=CAN_RX_FIFO0;//采用FIFO0
	CAN_FilterType.FilterMode=CAN_FILTERMODE_IDMASK;//采用掩码模式
	CAN_FilterType.FilterScale=CAN_FILTERSCALE_32BIT;//采用32位掩码模式
	CAN_FilterType.FilterActivation=ENABLE; //打开过滤器
	CAN_FilterType.SlaveStartFilterBank=14;
	if(HAL_CAN_ConfigFilter(&hcan1,&CAN_FilterType)!=HAL_OK)//初始化过滤器
	{
		Error_Handler();
	}
	if(HAL_CAN_ActivateNotification(&hcan1,CAN_IT_RX_FIFO0_MSG_PENDING)!=HAL_OK)//开启接受邮箱0挂起中断
	{
		Error_Handler();
	}
	if(HAL_CAN_Start(&hcan1)!=HAL_OK)//打开can
	{
		Error_Handler();
	}
}

void CAN2_Config(void)
{
	CAN_FilterTypeDef CAN_FilterType;
	CAN_FilterType.FilterBank=14;
	CAN_FilterType.FilterIdHigh=0x0000;
	CAN_FilterType.FilterIdLow=0x0000;
	CAN_FilterType.FilterMaskIdHigh=0x0000;
	CAN_FilterType.FilterMaskIdLow=0x0000;
	CAN_FilterType.FilterFIFOAssignment=CAN_RX_FIFO1;
	CAN_FilterType.FilterMode=CAN_FILTERMODE_IDMASK;
	CAN_FilterType.FilterScale=CAN_FILTERSCALE_32BIT;
	CAN_FilterType.FilterActivation=ENABLE;
	CAN_FilterType.SlaveStartFilterBank=14;
	if(HAL_CAN_ConfigFilter(&hcan2,&CAN_FilterType)!=HAL_OK)
	{
		Error_Handler();
	}
	if(HAL_CAN_ActivateNotification(&hcan2,CAN_IT_RX_FIFO1_MSG_PENDING)!=HAL_OK)
	{
		Error_Handler();
	}
	if(HAL_CAN_Start(&hcan2)!=HAL_OK)
	{
		Error_Handler();
	}
}
/***********************************************
函数功能：can发送数据
入口参数：
			ide：	0：标准帧
					1：扩展帧
			id：	帧ID
			len：	数据长度
			data：	数据
返回值：0：成功。1：失败
************************************************/
uint8_t Can1_TxMessage(uint8_t ide,uint32_t id,uint8_t len,uint8_t *data)
{
	uint32_t   TxMailbox;
	CAN_TxHeaderTypeDef CAN_TxHeader;
	HAL_StatusTypeDef   HAL_RetVal; 
	CAN_TxHeader.IDE = CAN_ID_STD;	//标准帧
	CAN_TxHeader.StdId = id;
	CAN_TxHeader.DLC = len;
	CAN_TxHeader.RTR = CAN_RTR_DATA;//数据帧,CAN_RTR_REMOTE遥控帧
	CAN_TxHeader.TransmitGlobalTime = DISABLE;
	while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan1) == 0);	// 如果三个发送邮箱都阻塞了就等待直到其中某个邮箱空闲
	if ((hcan1.Instance->TSR & CAN_TSR_TME0) != RESET) {
		// 检查发送邮箱0状态 如果邮箱0空闲就将待发送数据放入FIFO0
		TxMailbox = CAN_TX_MAILBOX0;
	} else if ((hcan1.Instance->TSR & CAN_TSR_TME1) != RESET) {
		TxMailbox = CAN_TX_MAILBOX1;
	} else if ((hcan1.Instance->TSR & CAN_TSR_TME2) != RESET) {
		TxMailbox = CAN_TX_MAILBOX2;
	}
	HAL_RetVal = HAL_CAN_AddTxMessage(&hcan1,&CAN_TxHeader,data,&TxMailbox);
	if(HAL_RetVal != HAL_OK)
		return 1;
	return 0;
}


/***********************************************
函数功能：can发送数据
入口参数：
			ide：	0：标准帧
					1：扩展帧
			id：	帧ID
			len：	数据长度
			data：	数据
返回值：0：成功。1：失败
************************************************/
uint8_t Can2_TxMessage(uint8_t ide,uint32_t id,uint8_t len,uint8_t *data)
{
	uint32_t   TxMailbox;
	CAN_TxHeaderTypeDef CAN_TxHeader;
	HAL_StatusTypeDef   HAL_RetVal; 
	CAN_TxHeader.IDE = CAN_ID_STD;	//标准帧
	CAN_TxHeader.StdId = id;
	CAN_TxHeader.DLC = len;
	CAN_TxHeader.RTR = CAN_RTR_DATA;//数据帧,CAN_RTR_REMOTE遥控帧
	CAN_TxHeader.TransmitGlobalTime = DISABLE;
	HAL_RetVal = HAL_CAN_AddTxMessage(&hcan2,&CAN_TxHeader,data,&TxMailbox);
	if(HAL_RetVal != HAL_OK)
		return 1;
	return 0;
}

/*
	
*/
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	HAL_StatusTypeDef RxState;
	RxState=HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0,&CAN1_RxHeader,Rx_Data1);
	while(RxState!=HAL_OK){}
		switch(CAN1_RxHeader.StdId){

		
		case 0x113:{ Shoot_Data.Shooter_barrel_heat_limit = (int16_t)(Rx_Data1[0] << 8 | Rx_Data1[1]);
								 Shoot_Data.Shooter_barrel_cooling_value = (int16_t)(Rx_Data1[2] << 8 | Rx_Data1[3]);
								 Shoot_Data.Shooter_17mm_1_barrel_heat = (int16_t)(Rx_Data1[4] << 8 | Rx_Data1[5]); 
								 Robot_id = Rx_Data1[6];
								 Gimbal_Output = Rx_Data1[7];break;} 

		case 0x205:{ Gimbol_Motor[0].Position = (int16_t)(Rx_Data1[0] <<8 | Rx_Data1[1]);
								 Gimbol_Motor[0].Speed = (int16_t)(Rx_Data1[2]<<8 | Rx_Data1[3]);break;}     //YAW
		
		case 0x206:{ Gimbol_Motor[1].Position = (int16_t)(Rx_Data1[0] << 8 | Rx_Data1[1]);       //PITCH
								 Gimbol_Motor[1].Speed = (int16_t)(Rx_Data1[2]<<8 | Rx_Data1[3]);break;}
		
	}
}



void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
	HAL_StatusTypeDef RxState;
	RxState=HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO1,&CAN2_RxHeader,Rx_Data2);
	while(RxState!=HAL_OK){}
		switch(CAN2_RxHeader.StdId){
					case 0x201:{ ShootMotor[2].Angle = (int16_t)(Rx_Data2[0] << 8 | Rx_Data2[1]);
							   ShootMotor[2].Speed = (int16_t)(Rx_Data2[2] << 8 | Rx_Data2[3]);
							   MOTOR_FEEDBACK[1] = ShootMotor[2].Angle/8192.0f*360.0f;			
							   Motor_Angle_Cal(1,360); break; }

			case 0x202 : { ShootMotor[0].Speed = (int16_t)(Rx_Data2[2] << 8 | Rx_Data2[3]); break;}//摩擦轮左
			case 0x203 : { ShootMotor[1].Speed = (int16_t)(Rx_Data2[2] << 8 | Rx_Data2[3]); break;}//摩擦轮右
		}
}


int16_t FollowAngle;
									
