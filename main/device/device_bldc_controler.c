#include "device_bldc_controler.h"

int16_t  EncoderA_counts,EncoderB_counts;

void bldc_controler_init(void)
{
    //Encoder Init
    dir_encoder_init(0,EncoderA_PNC,EncoderA_DIR);
    dir_encoder_init(1,EncoderB_PNC,EncoderB_DIR);
    //PWM OUT
    pwm_init(0,1000,MotorA_PWM_CH,MotorA_PWM);
    pwm_init(0,1000,MotorB_PWM_CH,MotorB_PWM);

    gpio_init(MotorA_DIR,GPO,0,GPO_PUSH_PULL);
    gpio_init(MotorB_DIR,GPO,0,GPO_PUSH_PULL);
}

void motor_out(motor_list motor_num,int duty)
{
    duty = _constrain(duty,-9000,9000);

    if(motor_num == MotorA)
    {
        if(duty>0) duty+=450;
        else if(duty<0) duty-=450;
        pwm_set_duty(MotorA_PWM_CH,abs(duty));
        gpio_set_level(MotorA_DIR,duty>0?1:0);
    }
    else if(motor_num == MotorB)
    {
        if(duty>0) duty+=450;
        else if(duty<0) duty-=450;
        pwm_set_duty(MotorB_PWM_CH,abs(duty));
        gpio_set_level(MotorB_DIR,duty>0?1:0);
    }
}

void get_encoder(void)
{
    get_encoder_count(0,&EncoderA_counts);
    get_encoder_count(1,&EncoderB_counts);

}