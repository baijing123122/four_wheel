#include "GimbolControl.h"
#include "bsp_can.h"
#include "INS_Task.h"
#include "struct_typedef.h"
#include "ModeControl.h"
#include "SolveTrajectory.h"
#include "auto_aim.h"
#include "Usb_Task.h"

int LastChange=0;
const fp32 *Gyro;

void GimbolTask(void const * argument)
{
	Gimbol_InitArgument();
	while(1)
	{
		GimbolControl();
		Send_Gimbol6020_Message();
		vTaskDelay(1);
	}
}

void GimbolControl(void)
{
	if(rc_mouse == STOP) 
	{
		Gimbol_Stop();
	}
	else
	{
		if(rc_mouse == RC)  //遥控器模式
		{
			//auto_aim = Enable;
			if(auto_aim == Enable)
			{
				if(st.tracking)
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
		
					if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;//限幅  4100 2700   4080 5500      pitch轴
					if(Gimbol_Motor[1].gyro_angle > 19) Gimbol_Motor[1].gyro_angle = 19;
				
				}
				else 
				{
					if(rc_ctrl.rc.ch[3]<5 && rc_ctrl.rc.ch[3]>-5) rc_ctrl.rc.ch[3]=0;//限幅
					if(rc_ctrl.rc.ch[2]<5 && rc_ctrl.rc.ch[2]>-5) rc_ctrl.rc.ch[2]=0;
	
					Gimbol_Motor[0].gyro_angle -= rc_ctrl.rc.ch[2]*0.0005;
					Gimbol_Motor[1].gyro_angle += rc_ctrl.rc.ch[3]*0.0005;
			
					if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;  //yaw轴
					if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
			
					if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;//限幅  4100 2700   4080 5500      pitch轴
					if(Gimbol_Motor[1].gyro_angle > 19) Gimbol_Motor[1].gyro_angle = 19;
				}
				
			}
			else
			{
				if(rc_ctrl.rc.ch[3]<5 && rc_ctrl.rc.ch[3]>-5) rc_ctrl.rc.ch[3]=0;//限幅
				if(rc_ctrl.rc.ch[2]<5 && rc_ctrl.rc.ch[2]>-5) rc_ctrl.rc.ch[2]=0;
	
				Gimbol_Motor[0].gyro_angle -= rc_ctrl.rc.ch[2]*0.0005;
				Gimbol_Motor[1].gyro_angle += rc_ctrl.rc.ch[3]*0.0005;
			
				if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;  //yaw轴
				if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
			
				if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;//限幅  4100 2700   4080 5500      pitch轴
				if(Gimbol_Motor[1].gyro_angle > 19) Gimbol_Motor[1].gyro_angle = 19;
			}
			

		}
		else if(rc_mouse == MOUSE)  //键鼠模式
		{		
			if(auto_aim == Enable)
			{
				if(st.tracking)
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
		
					if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;//限幅  4100 2700   4080 5500      pitch轴
					if(Gimbol_Motor[1].gyro_angle > 19) Gimbol_Motor[1].gyro_angle = 19;
				
				}
				else 
				{
					Gimbol_Motor[0].gyro_angle -= rc_ctrl.mouse.x*0.008;
					Gimbol_Motor[1].gyro_angle += rc_ctrl.mouse.y*0.007;//0.05
					
					if(ShuaitouFlag != LastChange)  //甩头键按下，头转180度
					{
						Gimbol_Motor[0].gyro_angle+=180;
						LastChange=ShuaitouFlag;
					}
				
					if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;//yaw轴
					if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
		
					if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;//限幅  4100 2700   4080 5500      pitch轴
					if(Gimbol_Motor[1].gyro_angle > 19) Gimbol_Motor[1].gyro_angle = 19;
				}
				
			}
			else
			{
				Gimbol_Motor[0].gyro_angle -= rc_ctrl.mouse.x*0.008;
				Gimbol_Motor[1].gyro_angle += rc_ctrl.mouse.y*0.007;//0.05
				
				if(ShuaitouFlag != LastChange)  //甩头键按下，头转180度
				{
					Gimbol_Motor[0].gyro_angle+=180;
					LastChange=ShuaitouFlag;
				}
				
				if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;//yaw轴
				if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
		
				if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;//限幅  4100 2700   4080 5500      pitch轴
				if(Gimbol_Motor[1].gyro_angle > 19) Gimbol_Motor[1].gyro_angle = 19;
			}

		}
		
		
		Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  //INS_angle_deg[0]:yaw轴
		//FF_P.Now_DeltIn = Gimbol_Motor[0].gyro_speed;
		Gimbol_Motor[0].Motorout = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);// + FeedForward_Calc(&FF_P);
		
		Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  //INS_angle_deg[2]:pitch轴
		Gimbol_Motor[1].Motorout = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed);
	}
}

void Gimbol_Stop(void)
{
	Gimbol_Motor[0].gyro_speed = 0;
	Gimbol_Motor[0].Motorout = 0;
	
	Gimbol_Motor[1].gyro_speed = 0;
	Gimbol_Motor[1].Motorout = 0;
	
	Gimbol_Motor[0].gyro_angle = INS_angle_deg[0];
	Gimbol_Motor[1].gyro_angle = INS_angle_deg[1];
}

void Send_Gimbol6020_Message(void)
{
	uint8_t Data[8];
	Data[0] = Gimbol_Motor[0].Motorout >> 8;
	Data[1] = Gimbol_Motor[0].Motorout;
	Data[2] = Gimbol_Motor[1].Motorout >> 8;
	Data[3] = Gimbol_Motor[1].Motorout;
	Can1_TxMessage(0,0x1FE,0x08,Data);
	//Can1_TxMessage(0,0x2FF,0x08,Data);
}

void Gimbol_InitArgument(void)
{
	Gyro = get_gyro_data_point();
	
	PID_struct_init(&Gimbol_Motor[0].Gimbol_PID_Position,PID_POSITION,WholeCircle,300,300,15,0,3); //YAW POSITION 300,300,15,0,0
	PID_struct_init(&Gimbol_Motor[1].Gimbol_PID_Position,PID_POSITION,WholeCircle,150,150,15,0,2); //PITCH POSITION 300,300,7,0,0
	
	PID_struct_init(&Gimbol_Motor[0].Gimbol_PID_Speed,PID_POSITION,HalfCircle,30000,1000,350,0,15); //30000,1000,185,0,20
	PID_struct_init(&Gimbol_Motor[1].Gimbol_PID_Speed,PID_POSITION,HalfCircle,30000,2000,230,0.1,0); //30000,1500,150,0,20
	  
	
	FEeedForward_Init(&FF_P,15,10,8000);
}



Gimbol_6020 Gimbol_Motor[2];
FeedForward_Typedef FF_P;
float YAW,PITCH;
