#include "device_key.h"


static uint32               scanner_period = 0;                                 // 按键的扫描周期
static uint32               key_press_time[KEY_NUMBER];                         // 按键信号持续时长
static key_state_enum       key_state[KEY_NUMBER];                              // 按键状态
static key_state_enum       key_laststate[KEY_NUMBER];                          // 上一次按键状态
static const gpio_num_t  key_index[KEY_NUMBER] = KEY_LIST;                   // 按键列表
uint8 key_press_state[KEY_NUMBER]={0};


//-------------------------------------------------------------------------------------------------------------------
// 函数简介     按键状态扫描
// 参数说明     void
// 返回参数     void
// 使用示例     key_scanner();
// 备注信息     这个函数放在主循环或者 PIT 中断中
//-------------------------------------------------------------------------------------------------------------------
void key_scanner (void)
{
    uint8 i = 0;
    for(i = 0; i < KEY_NUMBER; i ++)
    {
      key_laststate[i]=key_state[i];
    }
    for(i = 0; i < KEY_NUMBER; i ++)
    {
        switch(key_state[i])
        {
            case KEY_RELEASE:
                if(KEY_RELEASE_LEVEL != gpio_get_level(key_index[i]))
                {
                    if(++ key_press_time[i] >= KEY_MAX_SHOCK_PERIOD / scanner_period)
                    {
                        key_state[i] = KEY_SHORT_PRESS;
                    }
                    else
                    {
                        key_state[i] = KEY_CHECK_SHOCK;
                    }
                }
                break;
            case KEY_CHECK_SHOCK:
                if(KEY_RELEASE_LEVEL != gpio_get_level(key_index[i]))
                {
                    if(++ key_press_time[i] >= KEY_MAX_SHOCK_PERIOD / scanner_period)
                    {
                        key_state[i] = KEY_SHORT_PRESS;
                    }
                }
                else
                {
                    key_state[i] = KEY_RELEASE;
                    key_press_time[i] = 0;
                }
                break;
            case KEY_SHORT_PRESS:
                if(++ key_press_time[i] >= KEY_LONG_PRESS_PERIOD / scanner_period)
                {
                    key_state[i] = KEY_LONG_PRESS;
                }
                if(KEY_RELEASE_LEVEL == gpio_get_level(key_index[i]))
                {
                    key_state[i] = KEY_RELEASE;
                    key_press_time[i] = 0;
                }
                break;
            case KEY_LONG_PRESS:
                if(KEY_RELEASE_LEVEL == gpio_get_level(key_index[i]))
                {
                    key_state[i] = KEY_RELEASE;
                    key_press_time[i] = 0;
                }
                break;

        }
    }
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     获取按键状态
// 参数说明     key_n           按键索引
// 返回参数     key_state_enum  按键状态
// 使用示例     key_get_state(KEY_1);
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
key_state_enum key_get_state (key_index_enum key_n)
{
    return key_state[key_n];
}
//-------------------------------------------------------------------------------------------------------------------
// @brief       获取上一次按键状态
// @param       key_n           按键索引
// @return      key_state_enum  按键状态
// Sample usage:                key_get_laststate(KEY_1);
//-------------------------------------------------------------------------------------------------------------------
key_state_enum key_get_laststate (key_index_enum key_n)
{
    return key_laststate[key_n];
}
//-------------------------------------------------------------------------------------------------------------------
// 函数简介     清除指定按键状态
// 参数说明     key_n           按键索引
// 返回参数     void            无
// 使用示例     key_clear_state(KEY_1);
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
void key_clear_state (key_index_enum key_n)
{
    key_state[key_n] = KEY_RELEASE;
    key_laststate[key_n] = KEY_RELEASE;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     清除所有按键状态
// 参数说明     void            无
// 返回参数     void            无
// 使用示例     key_clear_all_state();
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
void key_clear_all_state (void)
{
    key_state[0] = KEY_RELEASE;
    key_state[1] = KEY_RELEASE;
    key_state[2] = KEY_RELEASE;
    key_state[3] = KEY_RELEASE;
    key_state[4] = KEY_RELEASE;
    key_state[5] = KEY_RELEASE;
}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     按键初始化
// 参数说明     period          按键扫描周期 以毫秒为单位
// 返回参数     void
// 使用示例     key_init(10);
// 备注信息
//-------------------------------------------------------------------------------------------------------------------
void key_init (uint32 period)
{
    uint8 loop_temp = 0; 
    for(loop_temp = 0; KEY_NUMBER > loop_temp; loop_temp ++)
    {
        gpio_init(key_index[loop_temp], GPI, GPIO_HIGH, GPI_PULL_UP);
        key_state[loop_temp] = KEY_RELEASE;
    }
    scanner_period = period;
}


uint8 isShortPress(key_index_enum key_n)
{
  if((key_get_laststate(key_n)==KEY_LONG_PRESS || key_get_laststate(key_n)==KEY_SHORT_PRESS) && key_get_state(key_n)==KEY_RELEASE)//鐭寜
      return 1;
  else if(key_get_laststate(key_n)==KEY_SHORT_PRESS && key_get_state(key_n)==KEY_LONG_PRESS)
  {
      return 0;
  }
  else
      return 0;
}


void key_switch(void)
{

    if(isShortPress(KEY_1))
    {
        key_press_state[KEY_1]=1;
    }
    if(isShortPress(KEY_2))
    {
        key_press_state[KEY_2]=1;
    }
    if(isShortPress(KEY_3))
    {
        key_press_state[KEY_3]=1;
    }
    if(isShortPress(KEY_4))
    {
        key_press_state[KEY_4]=1;
    }

}