#ifndef _driver_flash_h_
#define _driver_flash_h_
#include "common_headfile.h"
#include "nvs_flash.h"
#define EEPROM_PAGE_LENGTH           (256)         // 每页可以存1024个uint32类型的数据

typedef union                                                                   // 固定的数据缓冲单元格式
{
    float   float_type;                                                         // float  类型
    uint32  uint32_type;                                                        // uint32 类型
    int32   int32_type;                                                         // int32  类型
    uint16  uint16_type;                                                        // uint16 类型
    int16   int16_type;                                                         // int16  类型
    uint8   uint8_type;                                                         // uint8  类型
    int8    int8_type;                                                          // int8   类型
}flash_data_union;                                                              // 所有类型数据共用同一个 32bit 地址

extern flash_data_union flash_union_buffer[EEPROM_PAGE_LENGTH];
extern float test;

void flash_init(void);
void flash_buffer_clear(void);
void flash_buffer_read(void);
void flash_buffer_write(void);
#endif