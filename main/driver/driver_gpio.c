#include "driver_gpio.h"

void  gpio_init (gpio_num_t pin, gpio_dir_enum dir, uint8 dat, gpio_mode_enum pinconf)
{
	gpio_reset_pin(pin);							//初始化引脚

    if(dir == GPO)
    {
        gpio_set_direction(pin,GPIO_MODE_DEF_OUTPUT);  //配置引脚为输出模式
        
    }    
    else
    {
       gpio_set_direction(pin,GPIO_MODE_DEF_INPUT);
       gpio_set_pull_mode(pin, pinconf == GPI_PULL_UP ? GPIO_PULLUP_ONLY : GPIO_PULLDOWN_ONLY);
    }
    gpio_set_level(pin, dat);
}

