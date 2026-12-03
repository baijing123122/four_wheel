#include "usb_task.h"
#include "tim.h"
#include "math.h"
#include "INS_Task.h"
#include "CRCs.h"
#include "usbd_cdc_if.h"
#include "bsp_can.h"
#include "referee.h"
#include "board_can.h"
#include "Ins_Task.h"

#define APP_RX_DATA_SIZE  2048
#define APP_TX_DATA_SIZE  2048

GimbalToVision Gim_To_Vis;
VisionToGimbal Vis_To_Gim;
VisionToGimbal Auto_Gim;

static uint8_t usb_tx_buf[APP_TX_DATA_SIZE];
static uint8_t usb_rx_buf[APP_RX_DATA_SIZE];

extern fp32 INS_angle[3] ; 

int Auto_Aim_Flag;

uint8_t crc_ok;
uint8_t color;

void AutoaimTask(void const * argument)
{ 
	osDelay(2000);
	while(1)
	{
		Usb_Receive();
		crc_ok = CRC16_Verify((uint8_t *)(&Vis_To_Gim), sizeof(VisionToGimbal));
	  Usb_Send();
		vTaskDelay(1);
	}
}

static void Usb_Send(void)
{
	Gimbal_Data(&Gim_To_Vis);
	memcpy(usb_tx_buf, &Gim_To_Vis, sizeof(GimbalToVision));
  CDC_Transmit_FS(usb_tx_buf, sizeof(GimbalToVision));
}

void Usb_Receive(void)
{
	CDC_Receive_FS(usb_rx_buf,sizeof(VisionToGimbal));
	if(usb_rx_buf[0] == 0x50)
	{
		memcpy(&Vis_To_Gim, usb_rx_buf, sizeof(VisionToGimbal));
		Autoaim_Data();
	}
}

void Autoaim_Data(void)
{
  Auto_Gim.head = Vis_To_Gim.head;
  Auto_Gim.mode = Vis_To_Gim.mode;
  Auto_Gim.yaw = Vis_To_Gim.yaw;
  Auto_Gim.yaw_vel = Vis_To_Gim.yaw_vel;
  Auto_Gim.yaw_acc = Vis_To_Gim.yaw_acc;
  Auto_Gim.pitch = -Vis_To_Gim.pitch;
  Auto_Gim.pitch_vel = Vis_To_Gim.pitch_vel;
  Auto_Gim.pitch_acc = Vis_To_Gim.pitch_acc;
  Auto_Gim.crc16 = Vis_To_Gim.crc16;
}

void Gimbal_Data(GimbalToVision *Gim_To_Vis_)
{
  Gim_To_Vis_->head =  0x53;
  Gim_To_Vis_->mode = 1;
  Gim_To_Vis_->q[0] = INS_quat[0];
  Gim_To_Vis_->q[1] = INS_quat[1];
  Gim_To_Vis_->q[2] = INS_quat[2];
  Gim_To_Vis_->q[3] = INS_quat[3];
  Gim_To_Vis_->yaw = INS_angle_deg[0]/180.0f*PI;
  Gim_To_Vis_->yaw_vel = INS_gyro[2];
  Gim_To_Vis_->pitch = -INS_angle_deg[2]/180.0f*PI;
  Gim_To_Vis_->pitch_vel = INS_gyro[1];
  Gim_To_Vis_->bullet_speed = 22.5;
  Gim_To_Vis_->bullet_count = 1;
  Append_CRC16_Check_Sum_SendData(Gim_To_Vis_,sizeof(GimbalToVision));
}

void Append_CRC16_Check_Sum_SendData(GimbalToVision * pchMessage, uint32_t dwLength)
{
  uint16_t w_crc = 0;
  if ((pchMessage == NULL) || (dwLength <= 2)) return;
  w_crc = CRC16_Calculate((uint8_t *)(pchMessage), dwLength - 2);
  pchMessage->crc16 = w_crc;
}
