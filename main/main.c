/*
 * SPDX-FileCopyrightText: 2020-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "common_headfile.h"


static const char *TAG = "example";

int imu_timer_num = 0;
QueueHandle_t imu_queue = 0;
int control_timer_num = 0;
QueueHandle_t control_queue = 0;

static tcp_transceiver_t tcp_trans;

static float vehicle_linear_vel = 0.0f;
static float vehicle_angular_vel = 0.0f;
static int16_t last_encoder_b = 0;

void calculate_velocity(void)
{
    static const float ENCODER_RESOLUTION = 1.0f;
    static const float WHEEL_RADIUS = 0.03f;
    static const float SAMPLE_TIME = 0.05f;
    
    int16_t encoder_diff = EncoderB_counts - last_encoder_b;
    last_encoder_b = EncoderB_counts;
    
    vehicle_linear_vel = (encoder_diff / ENCODER_RESOLUTION) * 
                         (2.0f * 3.14159f * WHEEL_RADIUS) / SAMPLE_TIME;
    
    vehicle_angular_vel = icm_data.gyro_z;
}

void tcp_status_generator(control_packet_t *packet)
{
    control_packet_init(packet);
    control_packet_set_type(packet, PACKET_TYPE_STATUS);
    
    control_packet_set_data(packet, 
                           vehicle_linear_vel, 
                           vehicle_angular_vel,
                           eulerAngle.pitch, 
                           eulerAngle.roll, 
                           eulerAngle.yaw);
    
    control_packet_set_mode(packet, MODE_MANUAL_CONTROL);
    control_packet_set_state(packet, car_state);
    control_packet_update_timestamp(packet);
    control_packet_increment_sequence(packet);
    control_packet_calculate_checksum(packet);
}

void tcp_command_callback(const control_packet_t *packet)
{
    if (packet->packet_type == PACKET_TYPE_COMMAND) {
        ESP_LOGI(TAG, "Received ROS command: lin=%.2f, ang=%.2f", 
                 packet->linear_velocity_x, 
                 packet->angular_velocity_z);
    } else if (packet->packet_type == PACKET_TYPE_MODE_SWITCH) {
        ESP_LOGI(TAG, "Received mode switch: %d", packet->mode);
    }
}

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
            
            static uint8_t vel_calc_counter = 0;
            vel_calc_counter++;
            if(vel_calc_counter >= 25)
            {
                calculate_velocity();
                vel_calc_counter = 0;
            }
        }
    }
}

void app_main(void)
{
    car_state = stop_state;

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
    
    imu_queue = IMUtimerInitConfig(1);
    control_queue = ControltimerInitConfig(2);

    ESP_LOGI(TAG, "Initializing WiFi AP...");
    wifi_init_ap();
    
    ESP_LOGI(TAG, "Initializing TCP transceiver...");
    tcp_transceiver_init(&tcp_trans, 8888);
    tcp_transceiver_set_status_generator(&tcp_trans, tcp_status_generator);
    tcp_transceiver_set_rx_callback(&tcp_trans, tcp_command_callback);
    tcp_transceiver_set_send_interval(&tcp_trans, 50);
    tcp_transceiver_start(&tcp_trans);
    
    ESP_LOGI(TAG, "System initialized, WiFi AP IP: %s", wifi_get_ap_ip());

    xTaskCreate(Menu_Task,"Menu_Task",2048,NULL,1,NULL);
    xTaskCreate(Control_Task,"Control_Task",2048,NULL,2,NULL);
    xTaskCreate(IMU_Task,"IMU_Task",2048,NULL,3,NULL);
    xTaskCreate(Lora3a22_Task,"Lora3a22_Task",2048,NULL,2,NULL);

    while (1) 
    {

        key_scanner();
        key_switch();

        // printf("%d,%d,%d,%d\r\n",lora3a22_uart_transfer.joystick[0],lora3a22_uart_transfer.joystick[1],lora3a22_uart_transfer.joystick[2],lora3a22_uart_transfer.joystick[3]);

        system_delay_ms(10);
    }
}
