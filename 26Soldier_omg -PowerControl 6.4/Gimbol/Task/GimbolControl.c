#include "GimbolControl.h"
#include "bsp_can.h"
#include "bsp_delay.h"
#include "INS_Task.h"
#include "usb_task.h"
#include "struct_typedef.h"
#include "ModeControl.h"
#include <math.h>
#include "ShootControl.h"
#include "board_can.h"

int LastChange=0,lost_counter=0,Pitch_Init=0;
const fp32 *Gyro;

void GimbolTask(void const * argument)
{
	Gimbol_InitArgument();
	while(1)
	{
		GimbolControl();
		Send_DM4310_Message();
		Send_Gimbol6020_Message();
		vTaskDelay(2);
	}
}

void GimbolControl(void)
{
	if(rc_mouse == STOP) 
	{
		Pitch_Init=1;
		Gimbol_Stop();
	}
	else
	{
		if(Pitch_Init)
		{
			Pitch_Init=0;
			Gimbol_Motor[1].gyro_angle = 0;
		}
		else
		{
			if(rc_mouse == RC)  //遥控器模式
			{
				if(auto_aim == Enable)  //开启自瞄(右键)
				{
					if (Auto_Gim.mode)//处在跟踪状态
					{
						Gimbol_Motor[0].gyro_angle =  Auto_Gim.yaw*57.3f; //+
						Gimbol_Motor[1].gyro_angle = 	Auto_Gim.pitch*57.3f;	//下 -
						
						if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;//yaw轴
						if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
						if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;
						if(Gimbol_Motor[1].gyro_angle > 50) Gimbol_Motor[1].gyro_angle = 50;
						
						Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].aim_PID_pos,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
						pid_calc(&Gimbol_Motor[0].aim_PID_speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
			
						Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].aim_PID_pos,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
						FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
						Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].aim_PID_speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
					}					
					else//无目标保持原状态
					{
						if(rc_ctrl.rc.ch[3]<5 && rc_ctrl.rc.ch[3]>-5) rc_ctrl.rc.ch[3]=0;//限幅
						if(rc_ctrl.rc.ch[2]<5 && rc_ctrl.rc.ch[2]>-5) rc_ctrl.rc.ch[2]=0;
				
						Gimbol_Motor[0].gyro_angle -= rc_ctrl.rc.ch[2]*0.001;
						Gimbol_Motor[1].gyro_angle += rc_ctrl.rc.ch[3]*0.001;
					
						if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;
						if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
						if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;
						if(Gimbol_Motor[1].gyro_angle > 50) Gimbol_Motor[1].gyro_angle = 50;
				
						Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
						pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
	
						Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
						FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
						Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
					}
				}
				else 
				{
					if(rc_ctrl.rc.ch[3]<5 && rc_ctrl.rc.ch[3]>-5) rc_ctrl.rc.ch[3]=0;//限幅
					if(rc_ctrl.rc.ch[2]<10 && rc_ctrl.rc.ch[2]>-10) rc_ctrl.rc.ch[2]=0;
				
					Gimbol_Motor[0].gyro_angle -= rc_ctrl.rc.ch[2]*0.001;
					Gimbol_Motor[1].gyro_angle += rc_ctrl.rc.ch[3]*0.001;
				
					if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;
					if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
					if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;
					if(Gimbol_Motor[1].gyro_angle > 50) Gimbol_Motor[1].gyro_angle = 50;
				
					Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
					pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
	
					Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
					FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
					Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
				}
			}
			
			else if(rc_mouse == MOUSE)  //键鼠模式
			{
				if(auto_aim == Enable)  //开启自瞄(右键)
				{
					if (Auto_Gim.mode)//处在跟踪状态
					{
						Gimbol_Motor[0].gyro_angle =  Auto_Gim.yaw*57.3f; //+
						Gimbol_Motor[1].gyro_angle = 	Auto_Gim.pitch*57.3f;	//下 -
						
						if(Gimbol_Motor[0].gyro_angle > 180) Gimbol_Motor[0].gyro_angle -= 360;//yaw轴
						if(Gimbol_Motor[0].gyro_angle < -180) Gimbol_Motor[0].gyro_angle += 360;
				
						if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;
						if(Gimbol_Motor[1].gyro_angle > 50) Gimbol_Motor[1].gyro_angle = 50;
						
						Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].aim_PID_pos,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
						pid_calc(&Gimbol_Motor[0].aim_PID_speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
			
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
				
						if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;
						if(Gimbol_Motor[1].gyro_angle > 50) Gimbol_Motor[1].gyro_angle = 50;
						
						Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
						pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
			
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
			
					if(Gimbol_Motor[1].gyro_angle < -15) Gimbol_Motor[1].gyro_angle = -15;//限幅  4100 2700   4080 5500      pitch轴
					if(Gimbol_Motor[1].gyro_angle > 50) Gimbol_Motor[1].gyro_angle = 50;
					
					Gimbol_Motor[0].gyro_speed = pid_calc(&Gimbol_Motor[0].Gimbol_PID_Position,INS_angle_deg[0],Gimbol_Motor[0].gyro_angle);  
					pid_calc(&Gimbol_Motor[0].Gimbol_PID_Speed,Gyro[2]*57.29578f,Gimbol_Motor[0].gyro_speed);
		
					Gimbol_Motor[1].gyro_speed = pid_calc(&Gimbol_Motor[1].Gimbol_PID_Position,INS_angle_deg[2],Gimbol_Motor[1].gyro_angle);  
					FF_P.Now_DeltIn = Gimbol_Motor[1].gyro_speed;
					Gimbol_Motor[1].Motorout = -(pid_calc(&Gimbol_Motor[1].Gimbol_PID_Speed,Gyro[1]*57.29578f,Gimbol_Motor[1].gyro_speed)-FeedForward_Calc(&FF_P));
				}
			}
		}
	}
}

void Gimbol_Stop(void)
{
	Gimbol_Motor[0].gyro_speed = 0;
	Gimbol_Motor[0].Motorout = 0;
	
	Gimbol_Motor[0].Gimbol_PID_Speed.pos_out = 0;
	
	Gimbol_Motor[1].gyro_speed = 0;
	Gimbol_Motor[1].Motorout = 0;
	
	Gimbol_Motor[0].gyro_angle = INS_angle_deg[0];
	Gimbol_Motor[1].gyro_angle = INS_angle_deg[2];
}

void Enable_Gimbol_Damiao(void)
{
	static int EnableFlag=0;
	static uint32_t enable_time;
	if(EnableFlag==1)
	{
		EnableFlag=0;
		start_motor(0x01);
		delay_ms(1);
	}
	if(Gimbal_Output==0)
	{
		enable_time = HAL_GetTick();
	}
	if(Gimbal_Output==1)
	{
		if((HAL_GetTick()-enable_time)>500&&(HAL_GetTick()-enable_time)<1000)EnableFlag=1;
	}
}

void Send_Gimbol6020_Message(void)
{
	uint8_t Data[8];
	
	Data[2] = Gimbol_Motor[1].Motorout >> 8;
	Data[3] = Gimbol_Motor[1].Motorout;
	
	Can1_TxMessage(0,0x1FF,0x08,Data);
}

void Send_DM4310_Message(void)
{
	if(auto_aim == Enable && Auto_Gim.mode)
		{ctrl_motor_4310(0x01,0,0,0,0,Gimbol_Motor[0].aim_PID_speed.pos_out);delay_ms(1);}
	else
		{ctrl_motor_4310(0x01,0,0,0,0,Gimbol_Motor[0].Gimbol_PID_Speed.pos_out);delay_ms(1);}
}

void Gimbol_InitArgument(void)
{
	Gyro = get_gyro_data_point();
	
	//YAW  Pos/Speed
	PID_struct_init(&Gimbol_Motor[0].Gimbol_PID_Position,PID_POSITION,WholeCircle,300,300,15,0,2); //YAW POSITION 300,300,15,0,0
	PID_struct_init(&Gimbol_Motor[0].Gimbol_PID_Speed,PID_POSITION,HalfCircle,10,4,0.010,0,0); //30000,1000,185,0,20
	
	//PITCH  Pos/Speed
	PID_struct_init(&Gimbol_Motor[1].Gimbol_PID_Position,PID_POSITION,WholeCircle,300,300,15,0,2); //PITCH POSITION 300,300,7,0,0
	PID_struct_init(&Gimbol_Motor[1].Gimbol_PID_Speed,PID_POSITION,HalfCircle,30000,2000,150,0.1,0); //30000,1500,150,0,20
	
	//YAW-AIM  Pos/Speed
	PID_struct_init(&Gimbol_Motor[0].aim_PID_pos,PID_POSITION,WholeCircle,300,300,30,0,0); //YAW POSITION 300,300,15,0,0
	PID_struct_init(&Gimbol_Motor[0].aim_PID_speed,PID_POSITION,HalfCircle,10,4,0.025,0.001,0); //30000,1000,185,0,20
	
	//PITCH-AIM  Pos/Speed
	PID_struct_init(&Gimbol_Motor[1].aim_PID_pos,PID_POSITION,WholeCircle,300,300,15,0.15,2); //PITCH POSITION 300,300,7,0,0
	PID_struct_init(&Gimbol_Motor[1].aim_PID_speed,PID_POSITION,HalfCircle,30000,2000,250,0.1,0); //30000,1500,150,0,20
	
	FEeedForward_Init(&FF_P,15,10,15000);
}

gimbol_motor Gimbol_Motor[2];
FeedForward_Typedef FF_P;
