#include "ModeControl.h"
#include "pos_angle.h"
#include "ANODT.h"
#include "ShootControl.h"
#include "board_can.h"
#include "vofa.h"
#include "GimbolControl.h"

void ModeTask(void const * argument)
{
	osDelay(2000);
	while(1)
	{
		Mode_Control();
		Vofa_Data();
//		auto_aim = Enable;
		vTaskDelay(10);
	}
}


void Mode_Control(void)
{
	RC_MouseControl(rc_ctrl,&rc_mouse);	//鼠标键盘模式选择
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

uint8_t ShuaitouFlag=0;
	
void ShootModeControl(enum RC_MOUSE * rc_mouse_, SHOOTMODE * shootmode_)
{
	static uint8_t  l,r,q,b;
	static uint32_t q_time,b_time,l_time;
	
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
			ANGLE[1].POS_ABS = 0;
		}
		else if(switch_is_up(rc_ctrl.rc.s[1]))
		{
			*shootmode_ = AllFire1;
		}
	}
	
	else if(*rc_mouse_ == MOUSE)
	{
		/*******右键检测,视觉自瞄开启*******/
		if(rc_ctrl.mouse.press_r==1 && r==0) 
		{
			r = 1;
		}
		else if(rc_ctrl.mouse.press_r==1 && r==1)
		{
			auto_aim = Enable;
			gimbolflag.AutoShootflag = 1;
		}
		else 
		{
			auto_aim = Disable;
			gimbolflag.AutoShootflag = 0;
			r = 0;			
		}

		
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
				if(Single_Mode) 
				{
					Single_Mode = 0;
					gimbolflag.SingleMode=0;
				}
				else if(!Single_Mode) 
				{
					Single_Mode = 1;
					gimbolflag.SingleMode=1;
				}
			}
		}
		
		/**********左键开火检测*********/
		if(Single_Mode)
		{
			if(rc_ctrl.mouse.press_l==1 && l==0) 
			{
				l_time=HAL_GetTick();
				l=1;
			}
			else if(rc_ctrl.mouse.press_l && l==1)
			{
				if(HAL_GetTick()-l_time < 500)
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
	
	/**********F键一键甩头*********/
//		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_F && f==0)
//		{
//			f=1;
//			f_time = HAL_GetTick();
//		}
//		else if(!(rc_ctrl.key.v&KEY_PRESSED_OFFSET_F) && f==1)
//		{
//			f=0;
//			if(HAL_GetTick()-f_time<500)
//			{
//				if(ShuaitouFlag==1) ShuaitouFlag=0;
//				else if(ShuaitouFlag==0) ShuaitouFlag=1;
//				Shuaitou=1;
//			}
//		}
	}
}



enum RC_MOUSE rc_mouse;
SHOOTMODE shootmode;
AUTO_AIM auto_aim;
bool Shuaitou,Single_Mode;
