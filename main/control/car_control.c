#include "car_control.h"

//extern
float mechanical_angle = 0;
float active_angle = 0;
int MotorB_speed=0;
int MotorA_speed=0;

int count5ms=0;//5ms角度、融合环
int count50ms=0;//50ms飞轮速度环

car_state_enum car_state = stop_state;

void Remote_Control(void)
{
    if (lora3a22_state_flag == 1)
   {
       if (lora3a22_finsh_flag == 1)
       {
            if(abs(lora3a22_uart_transfer.joystick[2])>10)
            {
                aim_servo_angle = aim_servo_angle*0.6 +(90 - ((float)(lora3a22_uart_transfer.joystick[2])/50))*0.4;
            }
            else
            {
                aim_servo_angle = 90;
            }
            //左摇杆向上或向下调整前进后退
            if(abs(lora3a22_uart_transfer.joystick[1])>10)
            {
                MotorB_speed = lora3a22_uart_transfer.joystick[1];
            }
            else
            {
                MotorB_speed = 0;
            }

          lora3a22_finsh_flag = 0;
       }
   }

}


void Control(void)
{
    //保护
    if(fabs(eulerAngle.roll)>45)
    {
        car_state = stop_state;
    }
    //运行
    if(car_state == balance_state)
    {
        Car_Balance();
    }
    else if(car_state == remote_state)
    {
        Remote_Control();
        Car_Balance();
    }
    else if (car_state == stop_state)
    {
        Car_Stop();
    }


}

void Car_Stop(void)
{
    //计时
    count5ms = (count5ms+1)%5;
    count50ms= (count50ms+1)%25;
    if(count50ms==0)
    {
        get_encoder();
    }

    PidReset(&P_angle_x);
    PidReset(&P_servo_balance);
    PidReset(&P_servo);
    PidReset(&P_gyro_x);
    PidReset(&P_speed);
    servo_angle = aim_servo_angle = 90;
    MotorA_speed = MotorB_speed = 0;
    motor_out(MotorA,MotorA_speed);
    motor_out(MotorB,MotorB_speed);
    Servo_Set(servo_angle);
}

void Car_Balance(void)
{
    //计时
    count5ms = (count5ms+1)%5;
    count50ms= (count50ms+1)%25;

//     //角速度环
    angle_velocity_Loc(&P_gyro_x,-(P_angle_x.out+icm_data.gyro_x)*100);
//     //角度环、舵机融合环
    if(count5ms==0)
    {
        // angle_Loc(&P_angle_x,-(P_speed.out+eulerAngle.roll-mechanical_angle),icm_data.gyro_x);//飞轮角度环
        angle_Loc(&P_servo_balance,P_angle_x.out*0.01,-0.001*icm_data.gyro_x);//舵机平衡
        angle_Loc(&P_servo,aim_servo_angle-90,0.001*icm_data.gyro_z);//舵机转向
        servo_angle=_constrain(90+P_servo_balance.out+P_servo.out,SERVO_MOTOR_L_MAX,SERVO_MOTOR_R_MAX);
        angle_Loc(&P_angle_x,-(P_speed.out+eulerAngle.roll-mechanical_angle-active_angle*(servo_angle-90)),icm_data.gyro_x);//飞轮角度环
    }
//     //速度环
    if(count50ms==0)
    {
        get_encoder();
        velocityLoc(&P_speed,-EncoderA_counts);//飞轮速度环
    }


//     //输出
// MotorA_speed=600;
    MotorA_speed = (int)P_gyro_x.out;
    motor_out(MotorA,MotorA_speed);
    motor_out(MotorB,MotorB_speed);
    Servo_Set(servo_angle);
    // Servo_Set(aim_servo_angle);
    

}