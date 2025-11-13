
#ifndef _PID_H_
#define _PID_H_
#include "common_headfile.h"

//PID结构体
typedef struct
{
    float                kp;         //P
    float                ki;         //I
    float                kd;         //D
    float                imax;       //积分限幅

    float                out_p;  //KP输出
    float                out_i;  //KI输出
    float                out_d;  //KD输出
    float                out;    //pid输出
    float                omax;    //pid输出

    float                integrator; //< 积分值
    float                last_error; //< 上次误差
    float                last_derivative;//< 上次误差与上上次误差之差
    unsigned long        last_t;     //< 上次时间
}pid_param_t;

//低通滤波器结构体
typedef struct
{
    float Tf; //!< Low pass filter time constant
    float y_prev; //!< filtered value in previous execution step
}LowPassFilter;

//PID
extern pid_param_t P_gyro_x;  //
extern pid_param_t P_go_speed;   //
extern pid_param_t P_angle_x;  //
extern pid_param_t P_speed;  //
extern pid_param_t P_angle_z;    //
extern pid_param_t P_search_line;    //
extern pid_param_t P_servo;
extern pid_param_t P_zero;
extern pid_param_t P_servo_balance;
//低通滤波
extern LowPassFilter  lpf_current_gyro;
extern LowPassFilter  lpf_current_gyro_z;

void lpf_init(void);//低通滤波器初始化
float lpf_operator(LowPassFilter* LPF,float x ,float dt);//低通滤波器
void PidInit(pid_param_t * pid);//pid初始化
float PidLocCtrl(pid_param_t * pid, float error);//位置式PID
float angle_velocity_Loc(pid_param_t * pid, float error);//位置式角速度环
float angle_Loc(pid_param_t * pid, float error,float kgyro);//位置式角度环
float velocityLoc(pid_param_t * pid, float error);
float PidIncCtrl(pid_param_t * pid, float error);//增量式pid
void Pid_Servo(pid_param_t * pid, float error,int16 gyro);
void PidReset(pid_param_t * pid);

#endif
