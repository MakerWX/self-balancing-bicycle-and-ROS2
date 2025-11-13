#ifndef _driver_timer_h_
#define _driver_timer_h_
#include "common_typedef.h"
#include "driver/gptimer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "freertos/queue.h"
//====================================================宏定义函数区====================================================

/**
 * @函数说明        定时器初始化配置
 * @传入参数        resolution_hz=定时器的分辨率  alarm_count=触发警报事件的目标计数值
 * @函数返回        创建的定时器回调队列
 */
QueueHandle_t IMUtimerInitConfig(uint32_t ms);
QueueHandle_t ControltimerInitConfig(uint32_t ms);

#endif