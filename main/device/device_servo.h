#ifndef _device_servo_h_
#define _device_servo_h_
#include "common_headfile.h"

#define SERVO_MOTOR_DUTY(x)         ((float)MAX_DUTY/(1000.0/(float)SERVO_MOTOR_FREQ)*(0.5+(float)(x)/90.0))
//舵机
#define SERVO_MOTOR_PWM             (GPIO_NUM_18)      // 定义主板上舵机对应引脚
#define SERVO_MOTOR_PWM_CH          (2)
#define SERVO_MOTOR_FREQ            (50 )                   // 定义主板上舵机频率  请务必注意范围 50-300
#define SERVO_MOTOR_L_MAX           (40 )                   // 定义主板上舵机活动范围 角度
#define SERVO_MOTOR_R_MAX           (140)                   // 定义主板上舵机活动范围 角度

extern float servo_angle;
extern float server_err;
extern float aim_servo_angle;
void Servo_init(void);
void Servo_Set(float angle);

#endif