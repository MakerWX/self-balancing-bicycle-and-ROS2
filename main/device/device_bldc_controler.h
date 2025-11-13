#ifndef _device_bldc_controler_h
#define _device_bldc_controler_h
#include "common_typedef.h"
#include "driver_pwm.h"
#include "driver_encoder.h"
#include "driver_gpio.h"

#define MotorA_DIR GPIO_NUM_13
#define MotorA_PWM GPIO_NUM_7
#define MotorA_PWM_CH 0
#define MotorB_DIR GPIO_NUM_4
#define MotorB_PWM GPIO_NUM_3
#define MotorB_PWM_CH 1

#define EncoderA_DIR GPIO_NUM_6
#define EncoderA_PNC GPIO_NUM_5
#define EncoderB_DIR GPIO_NUM_2
#define EncoderB_PNC GPIO_NUM_1

typedef enum{
    MotorA,
    MotorB,
}motor_list;

extern int16_t  EncoderA_counts,EncoderB_counts;

void bldc_controler_init(void);
void motor_out(motor_list motor_num,int duty);
void get_encoder(void);


#endif