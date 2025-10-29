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
        show_string(0,0,"IPS Test");
        show_int(0,1,imu963ra_acc_x,6);
        show_int(0,2,imu963ra_acc_y,6);
        show_int(0,3,imu963ra_acc_z,6);
        show_int(0,4,imu963ra_gyro_x,6);
        show_int(0,5,imu963ra_gyro_y,6);
        show_int(0,6,imu963ra_gyro_z,6);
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

void app_main(void)
{
    //device init
    // imu963ra_init();
    Attitude_Init();
    display_init();
    display_clear();

    gpio_init(1,GPO,1,GPO_PUSH_PULL);
    // // 初始化定时器 1秒进入回调函数一次
    // imu_queue = timerInitConfig(1);
    gpio_set_level(1, 1);
    //RTOS INIT
    xTaskCreate(Menu_Task,"Menu_Task",4096,NULL,1,NULL);
    // xTaskCreate(IMU_Task,"IMU_Task",2048,NULL,2,NULL);

    while (1) 
    {
        
        // printf("%.1f,%.1f,%.1f\r\n",eulerAngle.pitch,eulerAngle.yaw,eulerAngle.roll);
        system_delay_ms(10);
    }
}
