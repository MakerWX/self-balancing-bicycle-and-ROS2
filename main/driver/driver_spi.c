#include "driver_spi.h"
#include "string.h"

void spi_write_8bit_register(spi_device_handle_t handle, const uint8 register_name, const uint8 data)
{
    uint8_t tx_data = data;
    // 定义数据发送接收结构体
    spi_transaction_t t;                        //配置位与默认一致，不需要修改
    memset(&t, 0, sizeof(t));                   //初始化结构体
    t.addr = register_name;
    t.length = 8*1;                //写入长度
    t.rxlength=0;
    t.tx_buffer =&tx_data;                      //写入的数据
    t.rx_buffer = NULL;                         //不需要读取数据
    spi_device_polling_transmit(handle, &t);
}

void spi_write_8bit_registers(spi_device_handle_t handle,const uint8 register_name, const uint8 *data, uint32 len)
{
    const uint32_t chunk_size = 256;  // ESP32-S3 SPI 最大单次传输长度
    spi_transaction_t t;

    for (uint32_t offset = 0; offset < len; offset += chunk_size) {
        uint32_t chunk_len = (len - offset) > chunk_size ? chunk_size : (len - offset);

        memset(&t, 0, sizeof(t));
        t.addr = (offset == 0) ? register_name : 0;  // 只有第一个 chunk 发地址
        t.length = chunk_len * 8;        // 单位是 bit
        t.rxlength = 0;
        t.tx_buffer = data + offset;
        t.rx_buffer = NULL;

        spi_device_polling_transmit(handle, &t);
    }
}
void spi_read_8bit_registers(spi_device_handle_t handle, const uint8 register_name, uint8 *data, uint32 len)
{
    spi_transaction_t t;                        //配置位与默认一致，不需要修改
    memset(&t, 0, sizeof(t));                   //初始化结构体
    t.addr =register_name;
    t.length = len * 8;              //读取长度
    t.rxlength = len * 8;
    t.rx_buffer = data;                      //读取数据
    spi_device_polling_transmit(handle, &t);
}

void spi_write_8bit(spi_device_handle_t handle, const uint8 data)
{
    esp_err_t ret;
    // 定义数据发送接收结构体
    spi_transaction_t t;                        //配置位与默认一致，不需要修改
    memset(&t, 0, sizeof(t));                   //初始化结构体
    t.length = 8*1;                //写入长度
    t.tx_buffer = &data;                      //写入的数据
    t.rx_buffer = NULL;                         //不需要读取数据
    ret=spi_device_polling_transmit(handle, &t);
    assert(ret==ESP_OK);      // 一般不会有问题

}
void spi_write_8bit_array(spi_device_handle_t handle, const uint8 *data, uint32 len)
{
    esp_err_t ret;
    // 定义数据发送接收结构体
    spi_transaction_t t;                        //配置位与默认一致，不需要修改
    memset(&t, 0, sizeof(t));                   //初始化结构体
    t.length = 8*len;                //写入长度
    t.tx_buffer = data;                      //写入的数据
    t.rx_buffer = NULL;                         //不需要读取数据
    ret=spi_device_polling_transmit(handle, &t);
    assert(ret==ESP_OK);      // 一般不会有问题
}

void spi_write_16bit(spi_device_handle_t handle, const uint16 data)
{
    spi_write_8bit(handle,data>>8);
    spi_write_8bit(handle,data);
}
void spi_write_16bit_array(spi_device_handle_t handle, const uint16 *data, uint32 len)
{
    esp_err_t ret;
    // 定义数据发送接收结构体
    spi_transaction_t t;                        //配置位与默认一致，不需要修改
    memset(&t, 0, sizeof(t));                   //初始化结构体
    t.length = 8*2*len;                //写入长度
    t.tx_buffer = data;                      //写入的数据
    t.rx_buffer = NULL;                         //不需要读取数据
    ret=spi_device_polling_transmit(handle, &t);
    assert(ret==ESP_OK);      // 一般不会有问题
}
