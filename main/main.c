/*
 * SPDX-FileCopyrightText: 2020-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "common_headfile.h"


static const char *TAG = "example";
//定时器配置
int imu_timer_num = 0;
QueueHandle_t imu_queue = 0;

void Menu_Task(void *pvParameters)
{
    while(1)
    {
        // Key_operation();
        // Menu_Show();
        show_string(0,0,"IPS TEST");

        system_delay_ms(10);
    }

}

// void IMU_Task(void *pvParameters)
// {
//     while(1)
//     {
//         if (xQueueReceive(imu_queue, &imu_timer_num, pdMS_TO_TICKS(2000)))
//         {
//             Attitude_Calculate();
//         } 
//     }
// }

// void BLDC_Task(void *pvParameters)
// {
//     while(1)
//     {
//         get_encoder();
        
//         system_delay_ms(100);
//     }
// }

void app_main(void)
{
    //device init
    // imu963ra_init();
    // Attitude_Init();
    display_init();
    display_clear();
    Menu_Init();
    flash_init();
    flash_buffer_read();
    bldc_controler_init();

    // // 初始化定时器 1秒进入回调函数一次
    // imu_queue = timerInitConfig(1);

    //RTOS INIT
    xTaskCreate(Menu_Task,"Menu_Task",4096,NULL,1,NULL);
    // xTaskCreate(BLDC_Task,"BLDC_Task",2048,NULL,1,NULL);
    // xTaskCreate(IMU_Task,"IMU_Task",2048,NULL,2,NULL);

    while (1) 
    {
        printf("encoder A:%d,encoder B:%d \r\n",EncoderA_counts,EncoderB_counts);
        system_delay_ms(10);
    }
}
