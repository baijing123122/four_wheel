#include "ModeControl.h"
#include "ChassisControl.h"
#include "PowerControl.h"

void ModeTask(void const * argument)
{
	while(1)
	{
		Mode_Control();
		vTaskDelay(10);
	}
}


void Mode_Control(void)
{
	RC_MouseControl(rc_ctrl,&rc_mouse);	//鼠标键盘模式选择
	ChassisModeCrl(rc_ctrl,&ChassisMode);//底盘模式设定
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

void ChassisModeCrl(RC_ctrl_t Rc,enum mode1 *Mode)
{
	static uint32_t e_time,z_time1,z_time2;//q_time,c_time,v_time
	static bool  e,shift,z,v;	//q,c,Ctrl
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
		
		/*******Shift键检测，加速跑***********/
		if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_SHIFT&&shift==0)
		{
			shift=1;
		}
		else if(rc_ctrl.key.v&KEY_PRESSED_OFFSET_SHIFT&&shift==1)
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

bool Shift_Fast_Flag,RestUIflag,ShuaitouFlag,Shuaitou;//Gyrate_Fast_Flag
enum RC_MOUSE rc_mouse;
enum mode1 ChassisMode;
