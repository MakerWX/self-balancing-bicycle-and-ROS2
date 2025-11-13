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
int control_timer_num = 0;
QueueHandle_t control_queue = 0;

void Lora3a22_Task(void *pvParameters)
{
    while(1)
    {
        lora3a22_uart_callback();

        system_delay_ms(50);
    }

}

void Menu_Task(void *pvParameters)
{
    while(1)
    {
        Key_operation();
        Menu_Show();

        system_delay_ms(10);
    }

}

void IMU_Task(void *pvParameters)
{
    while(1)
    {
        if (xQueueReceive(imu_queue, &imu_timer_num, pdMS_TO_TICKS(2000)))
        {
            Attitude_Calculate();
        } 
    }
}

void Control_Task(void *pvParameters)
{
    while(1)
    {
        if (xQueueReceive(control_queue, &control_timer_num, pdMS_TO_TICKS(2000)))
        {
            Control();
        }
    }
}

void app_main(void)
{
    //state init
    car_state = stop_state;

    //device init
    Servo_init();
    imu963ra_init();
    Attitude_Init();
    display_init();
    display_clear();
    Menu_Init();
    key_init(10);
    flash_init();
    flash_buffer_read();
    bldc_controler_init();
    lora3a22_init();
    
    
    // 初始化定时器 1秒进入回调函数一次
    imu_queue = IMUtimerInitConfig(1);
    control_queue = ControltimerInitConfig(2);

    //RTOS INIT
    xTaskCreate(Menu_Task,"Menu_Task",2048,NULL,1,NULL);
    xTaskCreate(Control_Task,"Control_Task",2048,NULL,2,NULL);
    xTaskCreate(IMU_Task,"IMU_Task",2048,NULL,3,NULL);
    xTaskCreate(Lora3a22_Task,"Lora3a22_Task",2048,NULL,2,NULL);

    while (1) 
    {

        key_scanner();
        key_switch();

        // printf("%f,%f,%f\r\n",eulerAngle.roll,eulerAngle.pitch,eulerAngle.yaw);
        // printf("%d,%d\r\n",EncoderA_counts,EncoderB_counts);
        // printf("%f,%f,%f\r\n",gyroscope[0],gyroscope[1],gyroscope[2]);
        // printf("%f,%f\r\n",P_speed.out,P_speed.out_i);
        printf("%d,%d,%d,%d\r\n",lora3a22_uart_transfer.joystick[0],lora3a22_uart_transfer.joystick[1],lora3a22_uart_transfer.joystick[2],lora3a22_uart_transfer.joystick[3]);

        system_delay_ms(10);
    }
}
