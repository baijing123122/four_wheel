#include "ModeControl.h"
#include "pos_angle.h"
#include "tim.h"
#include "GimbolControl.h"
#include "PowerControl.h"
#include "ANODT.h"
#include "ShootControl.h"
#include "Vofa.h"


void ModeTask(void const * argument)
{
	osDelay(2000);
	while(1)
	{
		Mode_Control();
		//auto_aim = Enable;
	//	ANOT_SendData1(ABS(ShootMotor[0].ShootPID.err[2]),0,0); //上位机发送函数
		Vofa_Data();
		vTaskDelay(10);
	}
}

void Mode_Control(void)
{
	RC_MouseControl(rc_ctrl,&rc_mouse);	//鼠标键盘模式选择
	ChassisModeCrl(rc_ctrl,&ChassisMode);//底盘模式设定
	ShootModeControl(&rc_mouse, &shootmode);

}

void RC_MouseControl(RC_ctrl_t Rc,enum RC_MOUSE *RCMode)
{
	if(switch_is_down(Rc.rc.s[0]))  
	{
		*RCMode=STOP;//停车
	}
	else if(switch_is_mid(Rc.rc.s[0])) 
	{
		*RCMode=MOUSE;//键盘鼠标模式
		//auto_aim = Disable;
	}
	else if(switch_is_up(Rc.rc.s[0])) 
	{
		*RCMode=RC;//遥控模式
		//auto_aim = Disable;
	}
		
}


void ShootModeControl(enum RC_MOUSE * rc_mouse_, SHOOTMODE * shootmode_)
{
	static uint8_t  l,q,r1,g,b,x,c;//R
	static uint32_t q_time,r1_time,g_time,b_time,l_time1,l_time2,x_time,c_time;// r_time1,r_time2R_time1,R_time2,l_time_start,l_time_end
	
	if(*rc_mouse_ == STOP) 
	{
		*shootmode_ = Stop;

	}
	
	else if(*rc_mouse_ == RC)
	{
		if(switch_is_down(rc_ctrl.rc.s[1]) )
		{
			*shootmode_ = Stop;
		}
		else if(switch_is_mid(rc_ctrl.rc.s[1]))
		{
			*shootmode_ = Prepare1;
			ANGLE[0].POS_ABS = 0;
		}
		else if(switch_is_up(rc_ctrl.rc.s[1]))
		{
			*shootmode_ = AllFire1;;
		}
	}
	
	else if(*rc_mouse_ == MOUSE)
	{
//		/*******右键检测,视觉自瞄开启*******/
//		if(rc_ctrl.mouse.press_r==1 && r==0) 
//		{
//			r = 1;
//		}
//		else if(rc_ctrl.mouse.press_r==1 && r==1)
//		{
//			auto_aim = Enable;
//		}
//		else 
//		{
//			auto_aim = Disable;
//			r = 0;			
//		}
		
		/******Q键检测,摩擦轮开启*********/
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_Q && q==0)
		{
			q_time=HAL_GetTick();
			q = 1;
		}
		else if(!(rc_ctrl.key.v&KEY_PRESSED_OFFSET_Q) && q == 1)
		{
			q = 0;
			if(HAL_GetTick()-q_time<500)
			{		
				if(*shootmode_ == Prepare) {*shootmode_ = Stop;}
				else if(*shootmode_ == Stop) {*shootmode_ = Prepare;}
			}
		}
		
		/******B键检测,单发模式*********/
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_B && b==0)
		{
			b_time=HAL_GetTick();
			b = 1;
		}
		else if(!(rc_ctrl.key.v&KEY_PRESSED_OFFSET_B) && b == 1)
		{
			b = 0;
			if(HAL_GetTick()-b_time<500)
			{		
				if(Single_Mode) {Single_Mode = 0;}
				else if(!Single_Mode) {Single_Mode = 1;}
			}
		}
		
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_X && x==0)
		{
			x_time=HAL_GetTick();
			x = 1;
		}
		else if(!(rc_ctrl.key.v&KEY_PRESSED_OFFSET_X) && x == 1)
		{
			x = 0;
			if(HAL_GetTick()-x_time<500)
			{		
				//_disable_irq();
				HAL_NVIC_SystemReset();
				
			}
		}
		
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_C && c==0)
		{
			c_time=HAL_GetTick();
			c = 1;
		}
		else if(!(rc_ctrl.key.v&KEY_PRESSED_OFFSET_C) && c == 1)
		{
			c = 0;
			if(HAL_GetTick()-c_time<500)
			{		
				if(must_fire==0) must_fire = 1;
				else if(must_fire==1)must_fire = 0;
			}
		}
		
		/**********左键开火检测*********/
		if(Single_Mode)
		{
			if(rc_ctrl.mouse.press_l==1 && l==0) 
			{
				l_time1=HAL_GetTick();
				l=1;
			}
			else if(rc_ctrl.mouse.press_l==1 && l==1)
			{
				l_time2=HAL_GetTick();
				if(l_time2-l_time1 < 500)
				{
					if(*shootmode_==Prepare) *shootmode_ = SingleFire;
				}
			}
			else 
			{
				if(*shootmode_ == SingleFire)
				{
					*shootmode_ = Prepare;
					ANGLE[1].POS_ABS = 0;
				}
				l = 0;
			}
		}
		else if(!Single_Mode)
		{
			if(rc_ctrl.mouse.press_l==1 && l==0) 
			{
				l = 1;
			}
			else if(rc_ctrl.mouse.press_l==1 && l==1)
			{
				if(*shootmode_==Prepare)*shootmode_ = AllFire;
			}
			else 
			{
				if(*shootmode_==AllFire)*shootmode_ = Prepare;
				l = 0;			
			}
		}
		
		/**********R键打开弹舱盖*********/
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_R && r1==0)
		{
			r1=1;
			r1_time = HAL_GetTick();
		}
		else if(!(rc_ctrl.key.v&KEY_PRESSED_OFFSET_R) && r1==1)
		{
			r1=0;
			if(HAL_GetTick()-r1_time<500)
			{
				if(DiancFlag == 0) {DiancFlag=1; __HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,300);}
				else if(DiancFlag == 1) {DiancFlag=0;	__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,1320);}
			}
		}
		
		/**********G键改变云台转向*********/
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_G && g==0)
		{
			g=1;
			g_time = HAL_GetTick();
		}
		else if(!(rc_ctrl.key.v&KEY_PRESSED_OFFSET_G) && g==1)
		{
			g=0;
			if(HAL_GetTick()-g_time<500)
			{
				if(ShuaitouFlag==1) ShuaitouFlag=0;
				else if(ShuaitouFlag==0)ShuaitouFlag=1;
				Shuaitou=1;
			}
		}
	}
}

void ChassisModeCrl(RC_ctrl_t Rc,enum mode1 *Mode)
{
	static uint32_t e_time,z_time1,z_time2;//q_time,r_time
	static bool  e,shift,z,r,v;	//q,v
  if(rc_mouse==MOUSE)
	{
		/********E键检测，小陀螺************/
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_E&&e==0)//检查e键有没有按下
		{
			e_time=HAL_GetTick();
			e=1;
		}
		else if(!(rc_ctrl.key.v&KEY_PRESSED_OFFSET_E)&&e==1)
		{
			e=0;
			if(HAL_GetTick()-e_time<500)
			{
				if(ChassisMode==follow) ChassisMode=gyro;
				else if(ChassisMode==gyro) ChassisMode=follow;
		  }
		}

		
		/*******右键检测,zimiao*******/
		if(rc_ctrl.mouse.press_r==1 && r==0) 
		{
			r=1;
		}
		else if(rc_ctrl.mouse.press_r==1 && r==1)
		{
			auto_aim = Enable;	
		}
		else 
		{
			auto_aim = Disable;
			r=0;			
		}
		
		/*******右键检测,加速跑*******/
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_SHIFT && shift==0) 
		{
			shift=1;
		}
		else if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_SHIFT && shift==1)
		{
			Shift_Fast_Flag=1;	
		}
		else 
		{
			Shift_Fast_Flag=0;
			shift=0;			
		}

		/*******Z键检测，重新发送所有UI***********/		
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_Z&&z==0) 
		{
			z_time1=HAL_GetTick();
			z=1;
		}
		else if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_Z&&z==1)		//点按时间
		{	
			z_time2=HAL_GetTick();				
			if(z_time1-z_time2>300)
			{
				RestUIflag=1;
			}
		}
		else
		{ 	
			z=0;
			RestUIflag=0;
		}
		
		/**********V键检测，加大力矩(飞坡)*********/
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_V && v==0)
		{
			v=1;
		}
		else if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_V && v==1 && Shift_Fast_Flag==1)
		{
			cap_state = 1;
		}
		else 
		{
			cap_state = 0;
			v = 0;			
		}
	}
}

bool Shift_Fast_Flag,RestUIflag,ShuaitouFlag,DiancFlag,Shuaitou,Single_Mode,must_fire=0;
enum RC_MOUSE rc_mouse;
SHOOTMODE shootmode;
AUTO_AIM auto_aim;
enum mode1 ChassisMode;
 
