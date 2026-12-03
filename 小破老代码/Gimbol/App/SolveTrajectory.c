#include <math.h>
#include "main.h"
#include "SolveTrajectory.h"
#include "usb_task.h"
#include "GimbolControl.h"
#include "ins_task.h"
#include <stdio.h>
SolveTrajectoryParams st;
tar_pos tar_position[4]; //最多只有四块装甲板
//float t = 0.8f; // 飞行时间

#define LARGE_ARMOR_WIDTH 0.35          //大装甲板宽度
#define SMALL_ARMOR_WIDTH 0.30       //小装甲板宽度
#define YAW_MOTOR_RES_SPEED 1.8f



float tnn;
uint8_t armor_choose = 1;
uint8_t suggest_fire = 0;

long int now_timestamp;
float est_x,est_y,est_z;
float t;      // 飞行时间

/*
@brief 单方向空气阻力弹道模型
@param s:m 距离
@param v:m/s 速度
@param angle:rad 角度
@return z:m
*/
float monoDirectionalAirResistanceModel(float s, float v, float angle)
{
		static float tnn_last = 0;
    tnn = st.xw/st.current_v;
		t=tnn;
    float z;
    //t为给定v与angle时的飞行时
    tnn = (float)((exp(st.k* s) - 1) / (st.k * v * cos(angle)));
		//tnn_last = tnn;
//	if(1 - (st.k * s)/(v*cos(angle)) > 0)
//	   tnn = -log(1 - (st.k * s) / (v * cos(angle))) / st.k;
	
	if(tnn < 0)
		tnn = 0;//tnn_last;//0;
//	  if (tnn<0||t>5) 
//		{
//			tnn =0;
//			return 0;
//		}
//		tnn = st.xw / st.current_v;
	  predict_time = tnn + DK_SJ;
    //z为给定v与angle时的高度
    z = (float)(v * sin(angle) * tnn - GRAVITY * tnn * tnn / 2.0f);
    return z; //m
}

/*
@brief pitch轴解算
@param s:m 距离
@param z:m 高度
@param v:m/s
@return angle_pitch:rad
*/
float pitchTrajectoryCompensation(float s, float z, float v)
{
    float z_temp, z_actual, dz;
    float angle_pitch;
    int i = 0;
    z_temp = z;  //高度 est_z + st.z_bias 目标高度加枪口偏置
	
    // iteration
    for (i = 0; i < 20; i++)  //积分 
    {
      angle_pitch = atan2(z_temp, s); // rad
      z_actual = monoDirectionalAirResistanceModel(s, v, angle_pitch); 
//			if(!z_actual)
//			{
//				angle_pitch = 0;
//				break;
//			}
			
        dz = 0.3f*(z - z_actual);
        z_temp = z_temp+ dz;
        if (fabsf(dz) < 0.0001f) //0.0001f
        {
            break;
        }
    }

    return angle_pitch;
}

/*
@brief 根据最优决策得出被击打装甲板 自动解算弹道
@param pitch:rad  传出pitch
@param yaw:rad    传出yaw
@param aim_x:传出aim_x  打击目标的x
@param aim_y:传出aim_y  打击目标的y
@param aim_z:传出aim_z  打击目标的z
*/

float Aim_x,Aim_y,Aim_z;
float pitch_offset_zui;
float predict_time_final;

void expected_preview_calc(void) {
	
	uint8_t target = vision_ctrl_data.target=Rmsg.state;            
  uint8_t id_num = vision_ctrl_data.id_num=Rmsg.id;            
  float yaw = vision_ctrl_data.yaw=Rmsg.yaw;                    
  float r1 = vision_ctrl_data.r1=Rmsg.r1;                      
  float r2 = vision_ctrl_data.r2=Rmsg.r2;                      
  float xc = vision_ctrl_data.x= Rmsg.x;                       
  float yc = vision_ctrl_data.y= Rmsg.y;                       
  float zc = vision_ctrl_data.z=Rmsg.z;                       
  float vx = vision_ctrl_data.vx=Rmsg.vx;     
  float vy = vision_ctrl_data.vy=Rmsg.vy;                      
  float vz = vision_ctrl_data.vz=Rmsg.vz;                      
  float vyaw = vision_ctrl_data.v_yaw=Rmsg.v_yaw;                 
  float dz = vision_ctrl_data.dz=Rmsg.dz;                      
  uint8_t armor_num = vision_ctrl_data.armor_num=Rmsg.armors_num;      
  uint32_t r_timestamp = vision_ctrl_data.r_timestamp=Rmsg.cap_timestamp; 
  uint16_t first_phase_1 = vision_ctrl_data.first_phase;
	
  float armor_x = 0.f, armor_y = 0.f, armor_z = 0.f;


  float allow_fire_ang_max = 0.f, allow_fire_ang_min = 0.f;

  // aim_status judge
  if (target == 1) {
		
    // Prediction
    // predict_time --> shoot delay
    // (now_timestamp - r_timestamp) --> vision calculate using time

		
    predict_time_final =
        (float)(now_timestamp - r_timestamp) / 1000 + predict_time;

    xc = xc + predict_time_final * vx;
    yc = yc + predict_time_final * vy;
    zc = zc + predict_time_final * vz;
		
    float predict_yaw = yaw + predict_time_final * vyaw;
		
		
    float center_theta = atan2(yc, xc);

    uint8_t use_1 = 1;
    float diff_angle = 2 * PI / armor_num;   //步兵 PI/2

    for (size_t i = 0; i < armor_num; i++) {
      float armor_yaw = predict_yaw + i * diff_angle;
      float yaw_diff = get_delta_ang_pi(armor_yaw, center_theta);
      if (fabsf(yaw_diff) < diff_angle / 2) {
        armor_choose = 1;

        // Only 4 armors has 2 radius and height
        float r = r1;
        armor_z = zc;
        if (armor_num == 4) {
          r = use_1 ? r1 : r2;
          armor_z = use_1 ? zc : (zc + dz);
        }

        // Robot state to armor
        armor_x = xc - r * cos(armor_yaw);
        armor_y = yc - r * sin(armor_yaw);

        // Calculate angle of advance

        float armor_z_next = zc;
        if (armor_num == 4) {
          r = !use_1 ? r1 : r2;
          armor_z_next = !use_1 ? zc : (zc + dz);
        }
        float next_armor_yaw =
            armor_yaw -
            sign(vyaw) * diff_angle;  // TODO: use future span to calculate
                                      // target delta angle
        float armor_x_next = xc - r * cos(next_armor_yaw);
        float armor_y_next = yc - r * sin(next_armor_yaw);

        float yaw_motor_delta =
            get_delta_ang_pi(atan2(armor_y, armor_x),
                             atan2(armor_y_next, armor_x_next));
        float angle_of_advance =
            fabsf(yaw_motor_delta) / YAW_MOTOR_RES_SPEED * fabsf(vyaw) / 2;

        float est_yaw;
				
        if (sign(vyaw) * yaw_diff < diff_angle / 2 - angle_of_advance ||
            angle_of_advance > diff_angle / 4) {
          est_x = armor_x;
          est_y = armor_y;
          est_z = armor_z;
          est_yaw = armor_yaw;
        } else {
          est_x = armor_x_next;
          est_y = armor_y_next;
          est_z = armor_z_next;
          est_yaw = next_armor_yaw;
        }
				
				Aim_x = Rmsg.x;
				Aim_y = Rmsg.y;
				Aim_z = est_z;
				

        // Calculate fire control params
        float armor_w;
        if (armor_num == 2 || id_num == 1)
          armor_w = LARGE_ARMOR_WIDTH;
        else
          armor_w = SMALL_ARMOR_WIDTH;
        float ax = est_x - 0.5f * armor_w * sin(est_yaw);//目标装甲左端的坐标
        float ay = est_y + 0.5f * armor_w * cos(est_yaw);
        float bx = est_x + 0.5f * armor_w * sin(est_yaw);//目标装甲右端的坐标
        float by = est_y - 0.5f * armor_w * cos(est_yaw);
        float angle_a = atan2(ay, ax);//目标装甲左端的极角（相对主视角的角度）。
        float angle_b = atan2(by, bx);//目标装甲右端的极角。
        float angle_c = atan2(est_y, est_x);//装甲板中心的极角。
        allow_fire_ang_max = angle_c - angle_b;//定义射击窗口的最大角度和最小角度。
        allow_fire_ang_min = angle_c - angle_a;

        break;
      } else {
        armor_choose = 0;
      }
      use_1 = !use_1;
    }
  }
	


	if(st.v_yaw > 0) pitch_offset = 0.03f;
	else if(st.v_yaw < 0) pitch_offset = 0.01f;
	
	if(fabs(st.v_yaw) < 1.5f) pitch_offset = 0.02f;
	PITCH = pitchTrajectoryCompensation(sqrt((est_x) * (est_x) + (est_y) * (est_y)) - st.s_bias,    //用空气阻力
            est_z + st.z_bias, st.current_v) + pitch_offset;                                    //用空气阻力
 //	  pitch_offset_zui = pitch_offset + (-3.0+st.xw)*0.008f;//不用空气阻力
 //  PITCH = atan2(est_z + st.z_bias, sqrt((est_x) * (est_x) + (est_y) * (est_y))) + pitch_offset_zui;  //不用空气阻力
	YAW = (float)(atan2(est_y, est_x)) + yaw_offset;
	
	_imu_eular_yaw = INS_angle_deg[0]/57.3f;
	yaw_ang_ref = YAW;
	
  fire_ctrl(allow_fire_ang_max, allow_fire_ang_min, target);
}


void fire_ctrl(float allow_fire_ang_max, float allow_fire_ang_min,
               uint8_t target) {
  if (target == 0 || armor_choose == 0) {
    suggest_fire = 0;
  } else if (target == 1) {
    float control_delta_angle =
        get_delta_ang_pi(yaw_ang_ref , _imu_eular_yaw);
    suggest_fire = (control_delta_angle < allow_fire_ang_max &&
                    control_delta_angle > allow_fire_ang_min);
  } else {
    // ERROR
    suggest_fire = 0;
  }

}

SolveTrajectoryParams st;
tar_pos tar_position[4]; //最多只有四块装甲板
