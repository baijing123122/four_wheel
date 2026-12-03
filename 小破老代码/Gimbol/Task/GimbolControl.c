#include "GimbolControl.h"
#include "bsp_can.h"
#include "bsp_delay.h"
#include "INS_Task.h"
#include "usb_task.h"
#include "struct_typedef.h"
#include "ModeControl.h"
#include "SolveTrajectory.h"
#include "auto_aim.h"
#include <math.h>
#include "ShootControl.h"
#include "board_can.h"

int LastChange=0,lost_counter=0,Pitch_Init=0;
const float *Gyro;
float pitch_offset; 

float YAW,PITCH,aim_x,aim_y,aim_z;

void GimbolTask(void const * argument)
{
	Gimbol_InitArgument();
	while(1)
	{
		GimbolControl();
		Send_Gimbol6020_Message();
		vTaskDelay(2);
	}
}

void GimbolControl(void)
{
	if(rc_mouse == STOP) 
	{
//		Pitch_Init=1;
		Gimbol_Stop();
	}
	else
	{
			if(rc_mouse == RC)  //遥控器模式
			{
				//auto_aim = Enable;
				if(auto_aim == Enable)  //开启自瞄(右键)
				{
					if (st.tracking)//处在跟踪状态
					{
						expected_preview_calc();
				
						CurrentPositionCalculate(&CT,AT.x,AT.y);

 
						Smsg.aim_x = CT.x;
						Smsg.aim_y = CT.y;
						Smsg.aim_z = CT.z;
						
						target_data.vx = st.vxw;
						target_data.vy = st.vyw;
						target_data.vz = st.vzw;
						target_data.x = st.xw;
						target_data.y = st.yw;
						target_data.z = st.zw;

						Gimbol_Motor[0].gyro_angle =  YAW*57.3f; //+
						Gimbol_Motor[1].gyro_angle = 	PITCH*57.3f;	//下 -
						
						if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;
						if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
						if(Gimbol_Motor[1].gyro_angle < -25) Gimbol_Motor[1].gyro_angle = -25;
						if(Gimbol_Motor[1].gyro_angle > 13) Gimbol_Motor[1].gyro_angle = 13;
				
						Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
						Gimbol_Motor[0].Motorout = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
	
						Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
						FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
						Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
					}					
					else//无目标保持原状态
					{
						if(rc_ctrl.rc.ch[3]<5 && rc_ctrl.rc.ch[3]>-5) rc_ctrl.rc.ch[3]=0;//限幅
						if(rc_ctrl.rc.ch[2]<5 && rc_ctrl.rc.ch[2]>-5) rc_ctrl.rc.ch[2]=0;
				
						Gimbol_Motor[0].gyro_angle -= rc_ctrl.rc.ch[2]*0.0005;
						Gimbol_Motor[1].gyro_angle += rc_ctrl.rc.ch[3]*0.001;
					
						if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;
						if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
						if(Gimbol_Motor[1].gyro_angle < -25) Gimbol_Motor[1].gyro_angle = -25;
						if(Gimbol_Motor[1].gyro_angle > 13) Gimbol_Motor[1].gyro_angle = 13;
				
						Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
						Gimbol_Motor[0].Motorout = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
	
						Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
						FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
						Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
					}
				}
				else 
				{
					if(rc_ctrl.rc.ch[3]<5 && rc_ctrl.rc.ch[3]>-5) rc_ctrl.rc.ch[3]=0;//限幅
					if(rc_ctrl.rc.ch[2]<5 && rc_ctrl.rc.ch[2]>-5) rc_ctrl.rc.ch[2]=0;
				
					Gimbol_Motor[0].gyro_angle -= rc_ctrl.rc.ch[2]*0.0005;
					Gimbol_Motor[1].gyro_angle += rc_ctrl.rc.ch[3]*0.001;
				
					if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;
					if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
					if(Gimbol_Motor[1].gyro_angle < -25) Gimbol_Motor[1].gyro_angle = -25;
					if(Gimbol_Motor[1].gyro_angle > 13) Gimbol_Motor[1].gyro_angle = 13;
				
					Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
					Gimbol_Motor[0].Motorout = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
	
					Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
					FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
					Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
				}
			}
			
			else if(rc_mouse == MOUSE)  //键鼠模式
			{
				//auto_aim = Enable;
				
				if(auto_aim == Enable)  //开启自瞄(右键)
				{
					if (st.tracking)//处在跟踪状态
					{
						expected_preview_calc();
				
						CurrentPositionCalculate(&CT,AT.x,AT.y);

 
						Smsg.aim_x = CT.x;
						Smsg.aim_y = CT.y;
						Smsg.aim_z = CT.z;
						
						target_data.vx = st.vxw;
						target_data.vy = st.vyw;
						target_data.vz = st.vzw;
						target_data.x = st.xw;
						target_data.y = st.yw;
						target_data.z = st.zw;

						Gimbol_Motor[0].gyro_angle =  YAW*57.3f; //+
						Gimbol_Motor[1].gyro_angle = 	PITCH*57.3f;	//下 -
						
						if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;//yaw轴
						if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
						if(Gimbol_Motor[1].gyro_angle < -25) Gimbol_Motor[1].gyro_angle = -25;
						if(Gimbol_Motor[1].gyro_angle > 13) Gimbol_Motor[1].gyro_angle = 13;
						
						Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].aim_PID_pos,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
						Gimbol_Motor[0].Motorout = pid_calc(&Gimbol_Motor[0].aim_PID_speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
			
						Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].aim_PID_pos,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
						FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
						Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].aim_PID_speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
					}					
					else//无目标保持原状态
					{
						Gimbol_Motor[0].gyro_angle -= rc_ctrl.mouse.x*0.008;
						Gimbol_Motor[1].gyro_angle += rc_ctrl.mouse.y*0.007;//0.05
						
						if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;//yaw轴
						if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
						if(Gimbol_Motor[1].gyro_angle < -25) Gimbol_Motor[1].gyro_angle = -25;
						if(Gimbol_Motor[1].gyro_angle > 13) Gimbol_Motor[1].gyro_angle = 13;
						
						Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
						Gimbol_Motor[0].Motorout = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
			
						Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
						FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
						Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
					}
					
					
				}
				else  //没有开启自瞄
				{
					Gimbol_Motor[0].gyro_angle -= rc_ctrl.mouse.x*0.008;
					Gimbol_Motor[1].gyro_angle += rc_ctrl.mouse.y*0.007;//0.05
					
					if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;//yaw轴
					if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
			
					if(Gimbol_Motor[1].gyro_angle < -25) Gimbol_Motor[1].gyro_angle = -25;//限幅  4100 2700   4080 5500      pitch轴
					if(Gimbol_Motor[1].gyro_angle > 13) Gimbol_Motor[1].gyro_angle = 13;
					
					Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
					Gimbol_Motor[0].Motorout = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
		
					Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
					FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
					Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
				}
			}
//		}
	}
}

void Gimbol_Stop(void)
{
	Gimbol_Motor[0].gyro_speed = 0;
	Gimbol_Motor[0].Motorout = 0;
	
	Gimbol_Motor[1].gyro_speed = 0;
	Gimbol_Motor[1].Motorout = 0;
	
	Gimbol_Motor[0].gyro_angle = INS_angle_deg[0];
	Gimbol_Motor[1].gyro_angle = INS_angle_deg[2];
}



void Send_Gimbol6020_Message(void)
{
	uint8_t Data[8];
	
	Data[0] = Gimbol_Motor[0].Motorout >> 8;
	Data[1] = Gimbol_Motor[0].Motorout;
//	Data[2] = Gimbol_Motor[1].Motorout >> 8;
//	Data[3] = Gimbol_Motor[1].Motorout;
	
	Data[2] = 0;
	Data[3] = 0;

	
	Can1_TxMessage(0,0x1FF,0x08,Data);
}


void Gimbol_InitArgument(void)
{
	Gyro = get_gyro_data_point();
	

	
	PID_struct_init(&Gimbol_Motor[0].Gimbol_PID_Position,PID_POSITION,WholeCircle,300,300,12,0,10); //YAW POSITION 300,300,12,0,10
	PID_struct_init(&Gimbol_Motor[1].Gimbol_PID_Position,PID_POSITION,WholeCircle,300,300,15,0,10); //PITCH POSITION 300,300,15,0,10
	PID_struct_init(&Gimbol_Motor[0].aim_PID_pos,PID_POSITION,WholeCircle,150,150,12,0,10); //YAW POSITION 300,300,15,0,0
	PID_struct_init(&Gimbol_Motor[1].aim_PID_pos,PID_POSITION,WholeCircle,150,150,15,0,10); //PITCH POSITION 300,300,7,0,0
	
	PID_struct_init(&Gimbol_Motor[0].Gimbol_PID_Speed,PID_POSITION,HalfCircle,30000,1000,200,0,5); //30000,1000,200,0,5
	PID_struct_init(&Gimbol_Motor[1].Gimbol_PID_Speed,PID_POSITION,HalfCircle,30000,2000,160,0,26); //30000,1500,160,0,26
	PID_struct_init(&Gimbol_Motor[0].aim_PID_speed,PID_POSITION,HalfCircle,30000,1000,200,0,5); //30000,1000,185,0,20
	PID_struct_init(&Gimbol_Motor[1].aim_PID_speed,PID_POSITION,HalfCircle,30000,2000,160,0,26); //30000,1500,150,0,20
	  
	FEeedForward_Init(&FF_P,10,5,15000);
}

gimbol_motor Gimbol_Motor[2];
FeedForward_Typedef FF_P;
