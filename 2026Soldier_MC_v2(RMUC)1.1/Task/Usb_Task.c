#include "usb_task.h"
#include "auto_aim.h"
#include "tim.h"
#include "math.h"
#include "INS_Task.h"
#include "CRCs.h"
#include "usbd_cdc_if.h"
#include "SolveTrajectory.h"
#include "bsp_can.h"
#include "referee.h"
#include "Ins_Task.h"

#define APP_RX_DATA_SIZE  2048
#define APP_TX_DATA_SIZE  2048


static uint8_t usb_tx_buf[APP_TX_DATA_SIZE];
static uint8_t usb_rx_buf[APP_RX_DATA_SIZE];

extern fp32 INS_angle[3] ; 


uint8_t crc_ok;
uint8_t color;

void AutoaimTask(void const * argument)
{ 
	osDelay(2000);
	Autoaim_Init();
	while(1)
	{
		judge();
		usb_recieve();
		crc_ok = CRC16_Verify((uint8_t *)(&Rmsg), sizeof(ReceivePacket));
		usb_send_AutoAim();
		vTaskDelay(1);
	}
}

void judge(void)
{		
	if(Robot_Status.robot_id<100)  color = 0; //red
	else color = 1;
	
}


static void usb_send_AutoAim(void)
{
	SendMessage_update(&Smsg);
	memcpy(usb_tx_buf, &Smsg, sizeof(SendPacket));
  CDC_Transmit_FS(usb_tx_buf, sizeof(SendPacket));
}


void usb_recieve(void)
{
	
//	CDC_Receive_FS(usb_rx_buf,sizeof(ReceivePacket));
	if(usb_rx_buf[0] == 0xA5)
	{
		memcpy(&Rmsg, usb_rx_buf, sizeof(ReceivePacket));
		Autoaim_Parm();
	}

}


void Autoaim_Parm(void)
{    
	  st.tracking =Rmsg.state;//Rmsg.state; // 0-untracking 1-tracking-aim 2-tracking-buff
		st.tar_yaw = Rmsg.yaw;
		st.v_yaw = Rmsg.v_yaw;
	
		st.armor_id = Rmsg.id;
		st.armor_num = Rmsg.armors_num;
		st.xw = Rmsg.x;
		st.yw = Rmsg.y;
		st.zw = Rmsg.z;
		st.vxw = Rmsg.vx;
		st.vyw = Rmsg.vy;
		st.vzw = Rmsg.vz;
		
		st.r1 = Rmsg.r1;
		st.r2 = Rmsg.r2;
		st.dz = Rmsg.dz; 
	  st.cap_timestamp=Rmsg.cap_timestamp;
	  st.t_offset = Rmsg.t_offset;
}



void SendMessage_update(SendPacket * Smsg_) //fa
{
	Smsg_->header = 0x5A;
	if(Robot_Status.robot_id<100)  Smsg_->detect_color = 1;
	else Smsg_->detect_color = 0;
	//Smsg_->detect_color = 0;
  //Smsg_->detect_color = 1;  // 0-red 1-blue
  Smsg_->reset_tracker = 0;
  //Smsg_->reserved = 6;
	Smsg_ ->task_mode = 1;
	Smsg_ ->is_play = 0;
	Smsg_ ->game_time = 1;//449;
	Smsg_->change_target = 0;
  Smsg_->roll = INS_angle[1];
  Smsg_->pitch = -INS_angle[2];
  Smsg_->yaw = INS_angle[0];
	Smsg_->aim_x = AT.x;
	Smsg_->aim_y = AT.y;
	Smsg_->aim_z = AT.z;
	Smsg_->timestamp = now_timestamp ;
	//Smsg_->timestamp = 1;
	Append_CRC16_Check_Sum_SendData(Smsg_,sizeof(SendPacket));
}



void Append_CRC16_Check_Sum_SendData(SendPacket * pchMessage, uint32_t dwLength)
{
  uint16_t w_crc = 0;
  if ((pchMessage == NULL) || (dwLength <= 2)) return;
  w_crc = CRC16_Calculate((uint8_t *)(pchMessage), dwLength - 2);
  pchMessage->checksum = w_crc;
}
                

// Calculate the shortest difference between two angles, ensuring result is in [-PI, PI]
float get_delta_ang_pi(float angle1, float angle2) {
    float delta = angle1 - angle2;
    // Normalize the result to the range [-PI, PI]
    while (delta > PI) {
        delta -= 2 * PI;
    }
    while (delta < -PI) {
        delta += 2 * PI;
    }
    return delta;
}

int sign(float value) {
    if (value > 0) {
        return 1;
    } else if (value < 0) {
        return -1;
    } else {
        return 0;
    }
}
							 
float predict_time;

VisionCtrlData vision_ctrl_data;
float yaw_ang_ref,_imu_eular_yaw;


ReceivePacket Rmsg;
SendPacket Smsg;
