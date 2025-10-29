#ifndef _driver_pwm_h_
#define _driver_pwm_h_
#include "common_typedef.h"
#include "driver/ledc.h"
#include "driver/gpio.h"
#include "driver_system.h"

//====================================================宏定义函数区====================================================

#define MAX_DUTY 10000
#define DUTY_CONVERT(uduty) (int)((float)(uduty)/10000*16384)

void pwm_init(ledc_timer_t timer,uint32_t freq,ledc_channel_t channel,int gpio_num);
void pwm_set_duty(ledc_channel_t channel,int duty);
#endif