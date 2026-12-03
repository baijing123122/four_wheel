#ifndef AUTO_AIM_H
#define AUTO_AIM_H
#include "main.h"
#include "usart.h"
#include <stdbool.h>
#include "cmsis_os.h"

typedef struct{
  float yaw;   //射击偏航角
  float pitch; //射击俯仰角
  float x;     //落点x坐标
  float y;     //落点y坐标
  float z;     //落点z坐标
}trajectory_data_t;//弹道参数


typedef struct{
  float x;
  float y;
  float z;
  float vx;
  float vy;
  float vz;
}target_data_t;//锁定目标的参数

void get_fire_flag(trajectory_data_t AimTra, trajectory_data_t CurTra);
void CurrentPositionCalculate(trajectory_data_t* CurTra,float armor_x, float armor_y);
float get_distance(float dx,float dy,float dz);



extern trajectory_data_t AT;//aim_trajectory;//瞄准的弹道数据
extern trajectory_data_t CT;//current_trajectory;//当前的弹道数据

extern float v17;//小弹丸初速度(m/s)
extern float v42;//大弹丸初速度(m/s)
extern float friction_coeff17;//17mm小弹丸受到的空气阻力系数//get_friction_coeff(0.53, 1.293, 0.00000227);
extern float friction_coeff42;//42mm大弹丸受到的空气阻力系数//get_friction_coeff(0.53, 1.293, 0.00001385);
extern target_data_t target_data;
extern bool FireFlag;//开火标志位






#endif
