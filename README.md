# 自平衡单车与ROS2虚拟环境

## 任务介绍

一辆动量轮驱动的自平衡单车，通过Wi-Fi/蓝牙和上位机连接，使用ros2在虚拟环境中显示车辆状态。通过上位机遥控或实体遥控器实现操控。

## 开发日志

### 11.18
    通信层开发:
    - 实现WiFi AP模式(SSID: ESP32_Bicycle, IP: 192.168.4.1)
    - 实现TCP服务器(端口8888, 50ms发送周期)
    - 定义35字节通信协议(支持STATUS/COMMAND/MODE_SWITCH)
    - 集成速度计算(M2编码器+陀螺仪融合)
    - TCP实时发送: 线速度、角速度、姿态角、车辆状态
    
    新增文件:
    - Driver: driver_wifi.h/c (WiFi AP驱动)
    - Device: device_control_protocol.h/c (通信协议)
    - Device: device_tcp_transceiver.h/c (TCP双向收发器)
    
### 11.13
    遥控能跑

### 10.31
    Driver:Uart
    Device:lora3a22、servo
    Code:pid

### 10.30
    Driver:flash
    Device:encoder
    Code:menu

### 10.29
    Common：headfile
    Driver：pwm、gpio、encoder
    Device：BLDCcontroller

### 10.28
    Code：gryoEKF
    Driver：timer

### 10.27
    Device：IPS200、imu963
    Driver：spi、gpio、system
    Common：font、typedef
## 技术点

1. 车模结构建模
2. 3D打印
3. 硬件电路设计
4. 电源管理
5. PCB焊接
6. 无刷电机控制算法（六步换相）
7. 舵机控制
8. 陀螺仪SPI通信
9. IPS屏幕SPI通信
10. 扩展卡尔曼滤波姿态解算
11. ESP32 ESP-IDF开发
12. 下位机人机交互界面开发
13. 串级PID
14. 动量轮平衡与舵机平衡
15. 串口通信
16. 摇杆控制器
17. ESP32 WI-FI/蓝牙通信
18. ros2开发
19. 虚拟环境中单车2自由度控制
20. 上位机参数显示界面
21. 上位机遥控器
22. 高速/倾倒保护

## 任务分配

### 1.实体车辆软硬件开发（ZXW）

- 选用esp32s3作为主控，wch无刷双路驱动作为动量轮和行进轮的驱动器。
- 配置外设驱动，实现单车的基本运行，包括：

  1.人机交互界面（屏幕SPI驱动+菜单+五项按钮）  
  2.陀螺仪外设驱动（SPI驱动、EKF姿态结算）  
  3.串级PID调参  （平衡）  
  4.遥控控制运动
- 已有主控开发板模块和wch驱动器，需绘制电源底板，实现模块（屏幕/陀螺仪/五项开关/遥控器接收端）之间的连接，以保持一体性。

### 2.上下位机通讯（JBZ）

- 选择合适的通讯方式（Wi-Fi/蓝牙），选择传输的参数，制定传输协议，实现上下位机通信。
- 下->上 ： 车体姿态、运动相关参数
- 上->下 ： 遥控数据

### 3.ROS2虚拟环境开发（ZYH+WYH）

- 车辆模型建模，可以简单建模一下
- 不考虑平衡，使用两轮阿克曼模型，在gazebo中先实现单车的运动（行进+转向）。
- 结合下位机传送的数据，显示在上位机中（陀螺仪姿态，速度曲线等）
- 结合下位机传送的运动数据，实现车辆在虚拟环境中的运动。
- 上位机遥控器编写，主要包括前进、后退、左转、右转、速度限幅调整等。
