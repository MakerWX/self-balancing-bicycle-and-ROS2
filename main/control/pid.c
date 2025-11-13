/*********************************************************************************************************************
* 修改记录
* 日期              作者                备注
* 2024-09-28       Loopy            first version
********************************************************************************************************************/
#include "pid.h"

pid_param_t P_gyro_x= {0 ,0 ,0 ,10000 ,0,0,0,0,8000,0,0,0,0};  //2.0 0 0 0  x轴角速度环
pid_param_t P_go_speed=  {0 ,0 ,0  ,0,0,0,0,0,7000,0,0,0,0};   //2.0 0 0 0 后轮速度环
pid_param_t P_angle_x= {0 ,0 ,0 ,100 ,0,0,0,0,900,0,0,0,0};  //275.0 1.0 0 200 x轴角度环
pid_param_t P_speed=  {0 ,0 ,0  ,2000,0,0,0,0,8000,0,0,0,0};  //0.13 0 0.006 100 飞轮速度环
pid_param_t P_servo_balance=  {0 ,0 ,0 ,0,0,0,0,0,50 ,0,0,0,0};    //2.0 0 0 0 舵机融合环
pid_param_t P_servo=  {0 ,0 ,0  ,0,0,0,0,0,50 ,0,0,0,0}; //舵机循迹环

LowPassFilter  lpf_current_gyro;
LowPassFilter  lpf_current_gyro_z;


void PidReset(pid_param_t * pid)
{
  pid->out_p     = 0;
  pid->out_i     = 0;
  pid->out_d     = 0;
  pid->out       = 0;
  pid->integrator= 0;
  pid->last_error= 0;
  pid->last_derivative   = 0;
  pid->last_t    = 0;
}

// pid参数初始化函数
void PidInit(pid_param_t * pid)
{
  pid->kp        = 0;
  pid->ki        = 0;
  pid->kd        = 0;
  pid->imax      = 0;
  pid->out_p     = 0;
  pid->out_i     = 0;
  pid->out_d     = 0;
  pid->out       = 0;
  pid->integrator= 0;
  pid->last_error= 0;
  pid->last_derivative   = 0;
  pid->last_t    = 0;
}
//位置式角速度环
float angle_velocity_Loc(pid_param_t * pid, float error)
{
  /* 累积误差 */
//  pid->integrator += error;

  /* 误差限幅 */
  pid->integrator = _constrain(pid->integrator, -pid->imax, pid->imax);


  pid->out_p = pid->kp * error;
 pid->out_i = pid->ki * pid->integrator;
  pid->out_d = pid->kd * (error - pid->last_error);

  pid->last_error = error;

  pid->out = pid->out_p + pid->out_d;
  pid->out  = _constrain(pid->out, -pid->omax, pid->omax);
  return pid->out;
}
//位置式角度环
float angle_Loc(pid_param_t * pid, float error,float kgyro)
{
  /* 累积误差 */
  pid->integrator += error;

  /* 误差限幅 */
  pid->integrator = _constrain(pid->integrator, -pid->imax, pid->imax);


  pid->out_p = pid->kp * error;
  pid->out_i = pid->ki * pid->integrator;
  pid->out_d = pid->kd * kgyro;

  pid->last_error = error;

  pid->out = pid->out_p + pid->out_i + pid->out_d;
  pid->out  = _constrain(pid->out, -pid->omax, pid->omax);
  return pid->out;
}
//飞轮位置式速度环
#define alpha1 0.3
float velocityLoc(pid_param_t * pid, float error)
{

  error =  error*(1-alpha1)+pid->last_error*alpha1;
  /* 累积误差 */
  pid->integrator += error;

  /* 误差限幅 */
  pid->integrator = _constrain(pid->integrator, -pid->imax, pid->imax);


  pid->out_p = pid->kp*0.001 * error;
  pid->out_i = pid->ki*0.001 * pid->integrator;
  pid->out_d = pid->kd*0.001 * (error - pid->last_error);

  pid->last_error = error;

  pid->out = pid->out_p + pid->out_i + pid->out_d;
  pid->out  = _constrain(pid->out, -pid->omax, pid->omax);
  return pid->out;
}
/*LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL
@函数名称：float constrain_float(float amt, float low, float high)
@功能说明：pid位置式控制器输出
@参数说明：pid     pid参数  error   pid输入误差
@调用方法：
QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ*/
float PidLocCtrl(pid_param_t * pid, float error)
{
  /* 累积误差 */
  pid->integrator += error;

  /* 误差限幅 */
  pid->integrator = _constrain(pid->integrator, -pid->imax, pid->imax);


  pid->out_p = pid->kp * error;
  pid->out_i = pid->ki * pid->integrator;
  pid->out_d = pid->kd * (error - pid->last_error);

  pid->last_error = error;

  pid->out = pid->out_p + pid->out_i + pid->out_d;
  pid->out  = _constrain(pid->out, -pid->omax, pid->omax);
  return pid->out;
}
/*LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL
@函数名称：float constrain_float(float amt, float low, float high)
@功能说明：pid增量式控制器输出
@参数说明：
@param    pid     pid参数
@param    error   pid输入误差
@备    注：
QQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQQ*/
float PidIncCtrl(pid_param_t * pid, float error)
{

  pid->out_p = pid->kp * (error - pid->last_error);
  pid->out_i = pid->ki * error;
  pid->out_d = pid->kd * ((error - pid->last_error) - pid->last_derivative);

  pid->last_derivative = error - pid->last_error;
  pid->last_error = error;

  pid->out += pid->out_p + pid->out_i + pid->out_d;
  pid->out  = _constrain(pid->out, -pid->omax, pid->omax);
  return pid->out;
}
//低通滤波初始化
void lpf_init(void)
{

    lpf_current_gyro.Tf = 0.08f;
    lpf_current_gyro.y_prev = 0;
    lpf_current_gyro_z.Tf = 0.08f;
    lpf_current_gyro_z.y_prev = 0;
}

float lpf_operator(LowPassFilter* LPF,float x ,float dt)
{

    float alpha = 0, y = 0;

    alpha = LPF->Tf / (LPF->Tf + dt);
    y = alpha * LPF->y_prev + (1.0f - alpha) *x;
    LPF->y_prev = y;

    return y;
}
void Pid_Servo(pid_param_t * pid, float error,int16 gyro)
{
  /* 累积误差 */
  pid->integrator += error;

  /* 误差限幅 */
  pid->integrator = _constrain(pid->integrator, -pid->imax, pid->imax);


  pid->out_p = pid->kp * error;
  pid->out_i = pid->ki * pid->integrator;
  pid->out_d = pid->kd * gyro;

  pid->last_error = error;
  pid->out = pid->out_p + pid->out_i + pid->out_d;
  pid->out = _constrain(pid->out, SERVO_MOTOR_L_MAX, SERVO_MOTOR_R_MAX);
}