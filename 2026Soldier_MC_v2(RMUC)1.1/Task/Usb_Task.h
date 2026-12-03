#ifndef __USBTASK_H
#define __USBTASK_H


#include "main.h"
#include "usart.h"
#include <stdbool.h>
#include "cmsis_os.h"


extern int outpost_HP;

//typedef struct
//{
//	uint8_t header;
//  uint8_t detect_color : 1;  // 0-red 1-blue
//  bool reset_tracker : 1;
//  uint8_t reserved : 6;
//  float roll;
//  float pitch;
//  float yaw;
//  float aim_x;
//  float aim_y;
//  float aim_z;
//  uint16_t checksum;
//}__attribute__((packed)) SendPacket;

typedef struct
{
	uint8_t header;
  uint8_t detect_color : 1;  // 0-red 1-blue
	uint8_t task_mode :2;
  bool reset_tracker : 1;
	uint8_t is_play :1;
	bool change_target :1;
  uint8_t reserved : 2;
  float roll;
  float pitch;
  float yaw;
  float aim_x;
  float aim_y;
  float aim_z;
	uint16_t game_time;
  uint32_t timestamp;
  uint16_t checksum;
}__attribute__((packed)) SendPacket;



//typedef struct
//{
//  uint8_t header;
//  bool tracking : 1;
//  uint8_t id : 3;          // 0-outpost 6-guard 7-base
//  uint8_t armors_num : 3;  // 2-balance 3-outpost 4-normal
//  uint8_t reserved : 1;
//  float x;					//ROS坐标系下的x
//  float y;					//ROS坐标系下的y
//  float z;					//ROS坐标系下的z
//  float yaw;				
//  float vx;					//ROS坐标系下的vx
//  float vy;					//ROS坐标系下的vy
//  float vz;					//ROS坐标系下的vz
//  float v_yaw;
//  float r1;
//  float r2;
//  float dz;
//  uint16_t checksum;
//}__attribute__((packed)) ReceivePacket;

typedef struct
{
  uint8_t header ;
  uint8_t state : 2;       // 0-untracking 1-tracking-aim 2-tracking-buff
  uint8_t id : 3;          // aim: 0-outpost 6-guard 7-base
  uint8_t armors_num : 3;  // 2-balance 3-outpost 4-normal
  float x;                 // aim: robot-center || buff: rune-center
  float y;                 // aim: robot-center || buff: rune-center
  float z;                 // aim: robot-center || buff: rune-center
  float yaw;               // aim: robot-yaw || buff: rune-theta
  // spd = a*sin(w*t)+b || spd > 0 ==> clockwise
  float vx;  // aim: robot-vx || buff: rune spin speed param - a
  float vy;  // aim: robot-vy || buff: rune spin speed param - b
  float vz;  // aim: robot-vz || buff: rune spin speed param - w
  float v_yaw;
  float r1;
  float r2;
  float dz;
  uint64_t cap_timestamp;  // (ms) frame capture time
  uint16_t t_offset;       // (ms) speed t offset
  uint16_t checksum;
}__attribute__((packed)) ReceivePacket;


typedef struct {
    uint8_t target;         // 是是是是是是小天才哦
    uint8_t id_num;         // ?? ID ???
    float yaw;              // ??????
    float r1, r2;           // ????(???????)
    float x, y, z;          // ?????? (????)
    float vx, vy, vz;       // ???? (??)
    float v_yaw;            // ????? (yaw ??)
    float dz;               // ??????
    uint8_t armor_num;      // ?????
    uint32_t r_timestamp;   // ???????
    uint16_t first_phase;   // ??????(?????)
} VisionCtrlData;


extern float predict_time;


float get_delta_ang_pi(float angle1, float angle2);
int sign(float value);
extern VisionCtrlData vision_ctrl_data;
extern float yaw_ang_ref,_imu_eular_yaw;
extern uint8_t suggest_fire;


void Autoaim_Init(void);
void SendMessage_update(SendPacket * Smsg_);
void usb_recieve(void);
static void usb_send_AutoAim(void);
void Append_CRC16_Check_Sum_SendData(SendPacket * pchMessage, uint32_t dwLength);
void Autoaim_Parm(void);

extern ReceivePacket Rmsg;
extern SendPacket Smsg;
void judge(void);










#endif
