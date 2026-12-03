#include "auto_aim.h"
#include "tim.h"
#include "math.h"
#include "INS_Task.h"
#include "CRCs.h"
#include "usbd_cdc_if.h"
#include "SolveTrajectory.h"

#define MAX_AIM_ERROR 0.05 //最大瞄准误差

extern fp32 INS_angle[3] ; 

trajectory_data_t AT;//aim_trajectory;//瞄准的弹道数据 
trajectory_data_t CT;//current_trajectory;//当前的弹道数据
target_data_t target_data;

float v17=25;//小弹丸初速度(m/s)
float v42=15;//大弹丸初速度(m/s)
float friction_coeff17 = 0.038;
float friction_coeff42 = 0.160;//42mm大弹丸受到的空气阻力系数//get_friction_coeff(0.53, 1.293, 0.00001385);



bool FireFlag = 0;//开火标志位

static float distance;//距离

/*
@brief 获取距离
@param x:m x方向上的距离
@param y:m y方向上的距离
@param z:m z方向上的距离
@return distance:m 水平距离
*/
float get_distance(float dx,float dy,float dz){
	return sqrt(pow(dx, 2) + pow(dy, 2) + pow(dz, 2));
}


/*
@brief 计算是否符合开火条件
@param AimTra:in 瞄准的弹道数据
@param CurTra:in 当前的弹道数据
*/
void get_fire_flag(trajectory_data_t AimTra, trajectory_data_t CurTra)
{
 float AimError = get_distance(AimTra.x - CurTra.x, AimTra.y - CurTra.y, AimTra.z - CurTra.z);
 FireFlag = AimError<=MAX_AIM_ERROR? 1 : 0 ;
}



/*
@brief 计算当前的弹道，返回当前的xyz坐标及yaw和pitch角度
@param armor_x:in 装甲板x坐标
@param armor_y:in 装甲板y坐标
*/
void CurrentPositionCalculate(trajectory_data_t* CurTra,float armor_x, float armor_y)
{
    distance = get_distance(armor_x, armor_y, 0);
    
    CurTra->x = distance*cos(INS_angle[0]);//当前落点的x坐标
    CurTra->y = distance*sin(INS_angle[0]);//当前落点的y坐标
    CurTra->z = monoDirectionalAirResistanceModel(distance, st.current_v, INS_angle_deg[1]);//计算当前落点的z坐标
	
    CurTra->pitch = INS_angle_deg[1];//当前落点的pitch角
    CurTra->yaw = INS_angle_deg[0];    //当前落点的yaw角
}

void Autoaim_Init(void)
{
	st.k = 0.092;
	st.s_bias = 0.19133f;
	st.z_bias = 0;
	st.bias_time = 300.0f;
	st.current_v = 22.0f;
}


