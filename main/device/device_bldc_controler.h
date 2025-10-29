#ifndef _device_bldc_controler_h
#define _device_bldc_controler_h
#include "common_typedef.h"
#include "driver_pwm.h"
#include "driver_encoder.h"
#include "driver_gpio.h"

#define MotorA_DIR GPIO_NUM_5
#define MotorA_PWM GPIO_NUM_6
#define MotorB_DIR GPIO_NUM_7
#define MotorB_PWM GPIO_NUM_8

#define EncoderA_DIR GPIO_NUM_9
#define EncoderA_PNC GPIO_NUM_10
#define EncoderB_DIR GPIO_NUM_11
#define EncoderB_PNC GPIO_NUM_12

typedef enum{
    MotorA,
    MotorB,
}motor_list;

void bldc_controler_init(void);
void motor_out(motor_list motor_num,int duty);
void get_encoder(void);


#endif