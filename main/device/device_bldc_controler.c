#include "device_bldc_controler.h"

int EncoderA_counts,EncoderB_counts;

void bldc_controler_init(void)
{
    //Encoder Init
    gpio_init(EncoderA_DIR,GPI,0,GPI_FLOATING_IN);
    gpio_init(EncoderB_DIR,GPI,0,GPI_FLOATING_IN);

    dir_encoder_init(0,EncoderA_PNC);
    dir_encoder_init(1,EncoderB_PNC);
    //PWM OUT
    pwm_init(0,1000,0,MotorA_PWM);
    pwm_init(0,1000,1,MotorB_PWM);

    gpio_init(MotorA_DIR,GPO,0,GPO_PUSH_PULL);
    gpio_init(MotorB_DIR,GPO,0,GPO_PUSH_PULL);
}

void motor_out(motor_list motor_num,int duty)
{
    if(motor_num == MotorA)
    {
        pwm_set_duty(0,abs(duty));
        gpio_set_level(MotorA_DIR,duty>0?1:0);
    }
    else if(motor_num == MotorB)
    {
        pwm_set_duty(1,abs(duty));
        gpio_set_level(MotorB_DIR,duty>0?1:0);
    }
}

void get_encoder(void)
{
    get_encoder_count(0,&EncoderA_counts);
    get_encoder_count(1,&EncoderB_counts);

    EncoderA_counts *= gpio_get_level(EncoderA_DIR)==0?-1:1;
    EncoderB_counts *= gpio_get_level(EncoderB_DIR)==0?-1:1;
}