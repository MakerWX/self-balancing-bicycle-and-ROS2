#ifndef _driver_encoder_h_
#define _driver_encoder_h_

#include "common_typedef.h"
#include "driver/pcnt.h"
#include "driver_gpio.h"

void dir_encoder_init(pcnt_unit_t unit,int pwm_pin,int dir_pin);
void get_encoder_count(pcnt_unit_t unit,int16_t  *encoder_value);

#endif