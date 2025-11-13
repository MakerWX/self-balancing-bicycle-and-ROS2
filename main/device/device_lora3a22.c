#include "device_lora3a22.h"

uint8   lora3a22_uart_data[LORA3A22_DATA_LEN]  = {0};               // 遥控器接收器原始数据

vuint8  lora3a22_finsh_flag = 0;                                    // 表示成功接收到一帧遥控器数据
vuint8  lora3a22_state_flag = 1;                                    // 遥控器状态(1表示正常，否则表示失控)
uint16  lora3a22_response_time = 0;

lora3a22_uart_transfer_dat_struct lora3a22_uart_transfer;

//--------------------------------  -----------------------------------------------------------------------------------
// 函数简介     lora3a22串口回调函数
// 参数说明     void
// 返回参数     void
// 使用示例     lora3a22_uart_callback();
// 备注信息     此函数需要在串口接收中断内进行调用
//-------------------------------------------------------------------------------------------------------------------


void lora3a22_uart_callback(void)
{
    static uint8 length = 0 ;
    uint8  parity_bit_sum  = 0, parity_bit  = 0;

    uart_get_buffered_data_len(LORA3A22_UART_INDEX, (size_t*)&length);

    uart_read_bytes(LORA3A22_UART_INDEX,lora3a22_uart_data,length,pdMS_TO_TICKS(1000));

    if((1 == length) && (LORA3A22_FRAME_STAR != lora3a22_uart_data[0]))
    {
        length =  0;
    }                                                             // 起始位判断

    if(LORA3A22_DATA_LEN <= length)                            	  // 数据长度判断
    {
        parity_bit = lora3a22_uart_data[1];
        lora3a22_uart_data[1] = 0;
        for(int  i = 0; i < LORA3A22_DATA_LEN; i ++)
        {
            parity_bit_sum += lora3a22_uart_data[i];
        }

        if (parity_bit_sum == parity_bit)                          // 和校验判断
        {
            lora3a22_finsh_flag = 1;
            lora3a22_state_flag = 1;
            lora3a22_response_time = 0;
            lora3a22_uart_data[1]= parity_bit;

            // 将接收到的数据拷贝到结构体中
            memcpy((uint8*)&lora3a22_uart_transfer, (uint8*)lora3a22_uart_data, \
            sizeof(lora3a22_uart_data));

        }
        else
        {
            lora3a22_finsh_flag = 0;
        }
        parity_bit_sum = 0;
        length = 0;
    }

}

//-------------------------------------------------------------------------------------------------------------------
// 函数简介     lora3a22初始化函数
// 参数说明     void
// 返回参数     void
// 使用示例     lora3a22_init();
// 备注信息
//-------------------------------------------------------------------------------------------------------------------

void lora3a22_init(void)
{
    uart_init_config(LORA3A22_UART_INDEX, LORA3A22_UART_BAUDRATE, LORA3A22_UART_TX_PIN, LORA3A22_UART_RX_PIN);

    // uart_rx_interrupt(LORA3A22_UART_INDEX, 1);
    // 设置串口中断回调函数
//    set_wireless_type(LORA3A22_UART, lora3a22_uart_callback);
}


//if (lora3a22_state_flag == 1)
//       {
//           if (lora3a22_finsh_flag == 1)
//           {
//
//               printf ("head = %d\r\n",lora3a22_uart_transfer.head);
//               //lora3a22 帧头
//
//               printf ("sum_check = %d\r\n",lora3a22_uart_transfer.sum_check);
//               //lora3a22 和校验
//
//               printf ("key0 = %d\r\n",lora3a22_uart_transfer.key[0]);
//               //左边摇杆按键
//               printf ("key1 = %d\r\n",lora3a22_uart_transfer.key[1]);
//               //右边摇杆按键
//
//               printf ("joystick[0] = %d\r\n",lora3a22_uart_transfer.joystick[0]);
//               //左边摇杆左右值
//               printf ("joystick[1] = %d\r\n",lora3a22_uart_transfer.joystick[1]);
//               //左边摇杆上下值
//               printf ("joystick[2] = %d\r\n",lora3a22_uart_transfer.joystick[2]);
//               //右边摇杆左右值
//               printf ("joystick[3] = %d\r\n",lora3a22_uart_transfer.joystick[3]);
//               //右边摇杆上下值
//
//              lora3a22_finsh_flag = 0;
//           }
//
//       }
//       else
//       {
//           printf("lora3a22 connection fail \r\n");
//       }
//
//       system_delay_ms(50);
