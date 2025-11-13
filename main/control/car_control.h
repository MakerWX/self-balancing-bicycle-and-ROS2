#ifndef _car_control_h_
#define _car_control_h_

#include "common_headfile.h"

typedef enum               
{
    stop_state =  0,         
    balance_state = 1,       
    remote_state = 2, 
}car_state_enum;

extern float mechanical_angle,active_angle;
extern int MotorB_speed,MotorA_speed;
extern car_state_enum  car_state;
void Control(void);
void Car_Balance(void);
void Car_Stop(void);

#endif