#include "driver_pwm.h"

void pwm_init(ledc_timer_t timer,uint32_t freq,ledc_channel_t channel,int gpio_num)
{
    // 准备并应用led PWM定时器配置
    ledc_timer_config_t ledc_timer = {
        .speed_mode       = LEDC_LOW_SPEED_MODE,          //LED模式 低速模式
        .timer_num        = timer,         //通道的定时器源    定时器0
        .duty_resolution  = LEDC_TIMER_14_BIT ,      //将占空比分辨率设置为13位
        .freq_hz          = freq,     // 设置输出频率为5 kHz
        .clk_cfg          = LEDC_AUTO_CLK       //设置LEDPWM的时钟来源 为自动
        //LEDC_AUTO_CLK = 启动定时器时，将根据给定的分辨率和占空率参数自动选择led源时钟
    };
    ledc_timer_config(&ledc_timer);

    // 准备并应用LEDC PWM通道配置
    ledc_channel_config_t ledc_channel = {
        .speed_mode     = LEDC_LOW_SPEED_MODE,            //LED模式 低速模式
        .channel        = channel,         //通道0
        .timer_sel      = timer,           //定时器源 定时器0
        .intr_type      = LEDC_INTR_DISABLE,    //关闭中断
        .gpio_num       = gpio_num,       //输出引脚  GPIO5
        .duty           = 0,                    // 设置占空比为0
        .hpoint         = 0
    };
    ledc_channel_config(&ledc_channel);
}

void pwm_set_duty(ledc_channel_t channel,int duty)
{
    duty = DUTY_CONVERT(_constrain(duty,0,MAX_DUTY));
    
    ledc_set_duty(LEDC_LOW_SPEED_MODE,channel,duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE,channel);
}