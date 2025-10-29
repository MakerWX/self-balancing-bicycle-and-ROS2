#ifndef _driver_spi_h_
#define _driver_spi_h_
#include "common_typedef.h"
#include "driver/spi_master.h"
//====================================================宏定义函数区====================================================

void spi_write_8bit_register(spi_device_handle_t handle, const uint8 register_name, const uint8 data);
void spi_write_8bit_registers(spi_device_handle_t handle,const uint8 register_name, const uint8 *data, uint32 len);

void spi_read_8bit_registers(spi_device_handle_t handle, const uint8 register_name, uint8 *data, uint32 len);

void        spi_write_8bit                  (spi_device_handle_t handle, const uint8 data);
void        spi_write_8bit_array            (spi_device_handle_t handle, const uint8 *data, uint32 len);

void        spi_write_16bit                 (spi_device_handle_t handle, const uint16 data);
void        spi_write_16bit_array           (spi_device_handle_t handle, const uint16 *data, uint32 len);



#endif