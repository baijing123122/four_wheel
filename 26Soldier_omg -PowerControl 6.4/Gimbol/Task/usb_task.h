#ifndef __USBTASK_H
#define __USBTASK_H

#include "main.h"

#include "usbd_cdc_if.h"
#include "CRCs.h"
#include "GimbolControl.h"
#include "Ins_Task.h"

#define APP_RX_DATA_SIZE  2048
#define APP_TX_DATA_SIZE  2048

static uint8_t usb_tx_buf[APP_TX_DATA_SIZE];
static uint8_t usb_rx_buf[APP_RX_DATA_SIZE];

#define PI 3.1415926f

typedef struct 
{
  uint8_t head;
  uint8_t mode;  // 0: 空闲, 1: 自瞄, 2: 小符, 3: 大符
  float q[4];    // wxyz顺序
  float yaw;
  float yaw_vel;
  float pitch;
  float pitch_vel;
  float bullet_speed;
  uint16_t bullet_count;  // 子弹累计发送次数
  uint16_t crc16;
}__attribute__((packed)) GimbalToVision;

typedef struct
{
  uint8_t head;
  uint8_t mode;  // 0: 不控制, 1: 控制云台但不开火，2: 控制云台且开火
  float yaw;
  float yaw_vel;
  float yaw_acc;
  float pitch;
  float pitch_vel;
  float pitch_acc;
  uint16_t crc16;
}__attribute__((packed)) VisionToGimbal;

void Usb_Task(void);

void Usb_Receive(void);
void Autoaim_Data(void);
static void Usb_Send(void);
void Gimbal_Data(GimbalToVision *Gim_To_Vis_);
void Append_CRC16_Check_Sum_SendData(GimbalToVision * pchMessage, uint32_t dwLength);

extern VisionToGimbal Auto_Gim;
extern int Auto_Aim_Flag;
extern uint8_t Crc_Check;

#endif
