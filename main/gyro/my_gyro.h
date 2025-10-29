/*********************************************************************************************************************
* 修改记录
* 日期              作者                备注
* 2024-09-24       Loopy            使用963ra但是六轴
********************************************************************************************************************/

#ifndef _MY_GYRO_H_
#define _MY_GYRO_H_
#define USE_963RA           (1)     //是否使用imu963ra
#define USE_660RA           (0)     //是否使用imu660ra
#define QUAT_MAGNETIC_MODE  (0)
#define delta_T     0.001f  //1ms计算一次
// #define M_PI        3.14159265358f
#define k_gyro M_PI / 180 / 14.3f
#define k_gyro2 M_PI / 180 / 16.4f
#define DEG_TO_RAD 0.017453293f
#define RAD_TO_DEG 57.2958f
#include "common_typedef.h"
#include "device_imu963ra.h"
extern float pit,yaw,rol;
extern int GyroOffset_init;
//朝前x朝左y朝上z

#define gyro_acc_x      (imu963ra_acc_x)
#define gyro_acc_y      (imu963ra_acc_y)
#define gyro_acc_z      (imu963ra_acc_z)
#define gyro_gyro_x     (imu963ra_gyro_x)
#define gyro_gyro_y     (imu963ra_gyro_y)
#define gyro_gyro_z     (imu963ra_gyro_z)
#define gyro_mag_x      (imu963ra_mag_x)
#define gyro_mag_y      (imu963ra_mag_y)
#define gyro_mag_z      (imu963ra_mag_z)
#define get_gyro()      imu963ra_get_gyro()
#define get_accdata()   imu963ra_get_acc()
#define get_mag()       imu963ra_get_mag()
#define gyro_init()     imu963ra_init()

typedef struct {
    float gyro_x;
    float gyro_y;
    float gyro_z;
    float acc_x;
    float acc_y;
    float acc_z;
    float gyro_x_fliter;
    float gyro_y_fliter;
    float gyro_z_fliter;
} icm_param_t;


typedef struct {
    float q0;
    float q1;
    float q2;
    float q3;
} quater_param_t;


typedef struct {
    float pitch;    //俯仰角
    float roll;     //偏航角
    float yaw;       //翻滚角
    float roll_offset;
} euler_param_t;


typedef struct {
    float Xdata;
    float Ydata;
    float Zdata;
} gyro_param_t;



extern euler_param_t eulerAngle;//欧拉角
extern icm_param_t icm_data;//陀螺仪六轴数据（滤波后）


#endif
