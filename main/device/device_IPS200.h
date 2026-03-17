/*********************************************************************************************************************
* TC264 Opensourec Library 即（TC264 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC264 开源库的一部分
*
* TC264 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          zf_device_ips200
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.10.2
* 适用平台          TC264D
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-09-15       pudding            first version
* 2023-04-28       pudding            增加中文注释说明
* 2023-10-07       pudding            SPI串口屏 修改数据传输方式，性能提升一倍左右
********************************************************************************************************************/
#ifndef _device_ips200_h
#define _device_ips200_h

#include "common_typedef.h"
#include "driver_system.h"
#include "driver/spi_master.h"
#include "driver/spi_common.h"
#include "driver/gpio.h"
#include "driver_spi.h"
#include "hal/gpio_types.h"
#include <string.h>
#include "driver_gpio.h"
#include "common_font.h"

//====================================================硬件 SPI 驱动====================================================
// 如果使用的是SPI 串口的两寸屏幕 SPI 驱动控制引脚 可以修改
#define IPS200_SPI_SPEED                (80*1000*1000)                          // 硬件 SPI 速率
#define IPS200_SPI                      (SPI3_HOST           )                      // 硬件 SPI 号
#define IPS200_SCL_PIN_SPI              (GPIO_NUM_14 )                      // 硬件 SPI SCK 引脚
#define IPS200_SDA_PIN_SPI              (GPIO_NUM_12 )                      // 硬件 SPI MOSI 引脚
#define IPS200_SDA_IN_PIN_SPI           (GPIO_NUM_NC )                      // 硬件 SPI MISO 引脚  IPS没有MISO引脚，但是这里任然需要定义，在spi的初始化时需要使用
//====================================================硬件 SPI 驱动====================================================

// 如果使用的是SPI 串口的两寸屏幕 SPI 驱动控制引脚 可以修改
#define IPS200_RST_PIN_SPI              (GPIO_NUM_11)                                 // (SPI串口)液晶复位引脚定义
#define IPS200_DC_PIN_SPI               (GPIO_NUM_8)                                 // (SPI串口)液晶命令位引脚定义
#define IPS200_CS_PIN_SPI               (GPIO_NUM_9)                                 // (SPI串口)液晶片选引脚定义
#define IPS200_BLk_PIN_SPI              (GPIO_NUM_10)                                 // (SPI串口)液晶背光引脚定义


#define IPS200_DEFAULT_DISPLAY_DIR      (IPS200_PORTAIT)                        // 默认的显示方向
#define IPS200_DEFAULT_PENCOLOR         (RGB565_RED    )                        // 默认的画笔颜色
#define IPS200_DEFAULT_BGCOLOR          (RGB565_WHITE  )                        // 默认的背景颜色
#define IPS200_DEFAULT_DISPLAY_FONT     (IPS200_8X16_FONT)                      // 默认的字体模式

// 控制语句
#define IPS200_RST(x)                   ((x) ? (gpio_high(ips_rst_pin))             : (gpio_low(ips_rst_pin)))
#define IPS200_BL(x)                    ((x) ? (gpio_high(ips_bl_pin))              : (gpio_low(ips_bl_pin)))
#define IPS200_DC(x)                    ((x) ? (gpio_high(IPS200_DC_PIN_SPI))       : (gpio_low(IPS200_DC_PIN_SPI)))
#define IPS200_CS(x)                    ((x) ? (gpio_high(IPS200_CS_PIN_SPI))       : (gpio_low(IPS200_CS_PIN_SPI)))
//==================================================定义 IPS200 基本配置================================================


//==================================================定义 IPS200 参数结构体===============================================
typedef enum
{
    IPS200_TYPE_SPI,                                                            // SPI 驱动
    IPS200_TYPE_PARALLEL8,                                                      // 并口驱动
}ips200_type_enum;

typedef enum
{
    IPS200_PORTAIT                      = 0,                                    // 竖屏模式
    IPS200_PORTAIT_180                  = 1,                                    // 竖屏模式  旋转180
    IPS200_CROSSWISE                    = 2,                                    // 横屏模式
    IPS200_CROSSWISE_180                = 3,                                    // 横屏模式  旋转180
}ips200_dir_enum;

typedef enum
{
    IPS200_6X8_FONT                     = 0,                                    // 6x8      字体
    IPS200_8X16_FONT                    = 1,                                    // 8x16     字体
    IPS200_16X16_FONT                   = 2,                                    // 16x16    字体 目前不支持
}ips200_font_size_enum;

extern  uint16  ips200_width_max;
extern  uint16  ips200_height_max;

//==================================================定义 IPS200 参数结构体===============================================

//==================================================声明 IPS200 基础函数================================================
void    ips200_clear                    (void);                                                                                // IPS200 清屏函数
void    ips200_full                     (const uint16 color);                                                                  // IPS200 屏幕填充函数
void    ips200_set_dir                  (ips200_dir_enum dir);                                                                 // IPS200 设置显示方向
void    ips200_set_font                 (ips200_font_size_enum font);                                                          // IPS200 设置显示字体
void    ips200_set_color                (const uint16 pen, const uint16 bgcolor);                                              // IPS200 设置显示颜色
void    ips200_draw_point               (uint16 x, uint16 y, const uint16 color);                                              // IPS200 画点函数
void    ips200_draw_line                (uint16 x_start, uint16 y_start, uint16 x_end, uint16 y_end, const uint16 color);      // IPS200 画线函数

void    ips200_show_char                (uint16 x, uint16 y, const char dat);
void    ips200_show_string              (uint16 x, uint16 y, const char dat[]);
void    ips200_show_int                 (uint16 x, uint16 y, const int32 dat, uint8 num);
void    ips200_show_uint                (uint16 x, uint16 y, const uint32 dat, uint8 num);
void    ips200_show_float               (uint16 x, uint16 y, const double dat, uint8 num, uint8 pointnum);

void    ips200_show_wave                (uint16 x, uint16 y, const uint16 *wave, uint16 width, uint16 value_max, uint16 dis_width, uint16 dis_value_max);                // IPS200 显示波形
void    ips200_show_chinese             (uint16 x, uint16 y, uint8 size, const uint8 *chinese_buffer, uint8 number, const uint16 color);                                 // IPS200 汉字显示

void    ips200_init                     (ips200_type_enum type_select);                                                         // 2寸 IPS液晶初始化
//==================================================声明 IPS200 基础函数================================================

//==================================================声明 IPS200 扩展函数================================================
#define display_init()                  ips200_set_dir(IPS200_PORTAIT);ips200_init(IPS200_TYPE_SPI);ips200_set_font(IPS200_8X16_FONT);ips200_set_color(RGB565_WHITE, RGB565_BLACK);ips200_full( RGB565_BLACK);
#define display_clear()                 ips200_clear();
#define FONT_H                          (16)//字符高度 用于换行
#define FONT_W                          (8)  //字符宽度 用于改变信息初始位置
#define show_string(x,y,data)           ips200_show_string(x,(y)*FONT_H,data)
#define show_float(x,y,data,num,pnum)   ips200_show_float(x,(y)*FONT_H,data,num,pnum)
#define show_int(x,y,data,num)          ips200_show_int(x,(y)*FONT_H,data,num)
#define show_uint(x,y,data,num)         ips200_show_uint(x,(y)*FONT_H,data,num)
#define draw_line(xstart,ystart,xend,yend,color)    ips200_draw_line(xstart,ystart,xend,yend,color)
#define draw_point(x,y,color)                       ips200_draw_point(x, y, color)
#define entries                         (6)
#define ENTY_START                      (3)  //每个条目开始的格数 因为要美观所以就加上->然后空了一格
#define DATA_START                      (18)  //根据变量名字进行定义过大会超过小也会
#define ENTRIES                         (19)  //一次显示的条目多少 ymax/FONT_H-1
#define ENTRIES_MID                     (10)  //中间值 ENTRIES/2(+1)

#endif // !_device_ips200_h
