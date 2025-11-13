#ifndef _device_key_h
#define _device_key_h

#include "common_headfile.h"
#include "driver_gpio.h"
//==================================================定义 按键 基本配置================================================
// 定义按键引脚 用户可以新增可以修改 默认定义四个按键
// 定义按键顺序对应下方 key_index_enum 枚举体中定义的顺序
// 如果用户可以新增按键 那么需要同步在下方 key_index_enum 枚举体中新增按键
#define KEY_LIST                    {GPIO_NUM_21,GPIO_NUM_15,GPIO_NUM_41,GPIO_NUM_16,GPIO_NUM_40}

#define KEY_RELEASE_LEVEL           (GPIO_LOW)                                 // 按键的默认状态 也就是按键释放状态的电平
#define KEY_MAX_SHOCK_PERIOD        (20       )                                 // 按键消抖检测时长 单位毫秒 低于这个时长的信号会被认为是杂波抖动
#define KEY_LONG_PRESS_PERIOD       (1000     )                                 // 最小长按时长 单位毫秒 高于这个时长的信号会被认为是长按动作
//==================================================定义 按键 基本配置================================================


//==================================================定义 按键 参数结构体===============================================
typedef enum
{
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_NUMBER,
}key_index_enum;                                                                // 按键索引 对应上方定义的按键引脚个数 默认定义四个按键

typedef enum
{
    KEY_RELEASE,                                                                // 按键释放状态
    KEY_CHECK_SHOCK,                                                            // 按键消抖状态
    KEY_SHORT_PRESS,                                                            // 按键短按状态
    KEY_LONG_PRESS,                                                             // 按键长按状态
}key_state_enum;
//==================================================定义 按键 参数结构体===============================================

extern uint8 key_press_state[KEY_NUMBER];

//==================================================声明 按键 基础函数===============================================
void            key_scanner             (void);                                 // 按键状态扫描
key_state_enum  key_get_state           (key_index_enum key_n);                 // 获取按键状态
key_state_enum  key_get_laststate       (key_index_enum key_n);                  // 获取上一次按键状态
void            key_clear_state         (key_index_enum key_n);                 // 清除指定按键状态
void            key_clear_all_state     (void);                                 // 清除所有按键状态
void            key_init                (uint32 period);                        // 按键初始化
uint8 isShortPress(key_index_enum);
void key_switch(void);
//==================================================声明 按键 基础函数===============================================



#endif