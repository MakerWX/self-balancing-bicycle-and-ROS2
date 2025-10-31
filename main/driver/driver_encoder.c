#include "driver_encoder.h"


void dir_encoder_init(pcnt_unit_t unit,int pwm_pin,int dir_pin)
{
    pcnt_config_t pcnt_config_0;

    pcnt_config_0.pulse_gpio_num = pwm_pin;  // 旋钮 A 相 (CLK)
    pcnt_config_0.ctrl_gpio_num = dir_pin;   // 旋钮 B 相 (DT)
    pcnt_config_0.channel = PCNT_CHANNEL_0;
    pcnt_config_0.unit = unit;
    pcnt_config_0.pos_mode = PCNT_COUNT_INC;  
    pcnt_config_0.neg_mode = PCNT_COUNT_DIS;  
    pcnt_config_0.lctrl_mode = PCNT_MODE_REVERSE; 
    pcnt_config_0.hctrl_mode = PCNT_MODE_KEEP;     
    pcnt_config_0.counter_h_lim = 32767;  // 计数上限
    pcnt_config_0.counter_l_lim = -32767; // 计数下限

    pcnt_unit_config(&pcnt_config_0);  // 初始化 PCNT
    pcnt_set_filter_value(unit, 1000);  // 设置滤波时间大小0-1023 这里不多说需要的看手册
    pcnt_filter_enable(unit);  // 启用滤波

    pcnt_counter_pause(unit);
    pcnt_counter_clear(unit);
    pcnt_counter_resume(unit);
}

void get_encoder_count(pcnt_unit_t unit,int16_t  *encoder_value)
{
    pcnt_get_counter_value(unit,encoder_value);
    pcnt_counter_clear(unit); 
}