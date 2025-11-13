#include "device_servo.h"

//extern
float servo_angle=90;//舵机旋转角度 90为正中间
float server_err=0;//软件零位矫正
float aim_servo_angle=90;

void Servo_init(void)
{
    pwm_init(1, SERVO_MOTOR_FREQ, SERVO_MOTOR_PWM_CH,SERVO_MOTOR_PWM);
}

void Servo_Set(float angle)
{
    pwm_set_duty(SERVO_MOTOR_PWM_CH, (uint32)SERVO_MOTOR_DUTY(_constrain(angle+server_err,SERVO_MOTOR_L_MAX+server_err,SERVO_MOTOR_R_MAX+server_err)));
}
