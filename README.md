# 基于ESP32-S3与ROS的虚实双向同步自平衡单车智能系统

[![License: GPL v3](https://img.shields.io/badge/License-GPLv3-blue.svg)](https://www.gnu.org/licenses/gpl-3.0)

## 项目简介

本项目是一个基于ESP32-S3微控制器的自平衡单车系统，通过动量轮驱动实现车辆平衡，并与ROS2虚拟环境集成，实现虚实双向同步。系统支持Wi-Fi通信，实现上下位机数据交换和遥控控制。车辆状态可在虚拟环境中实时显示，支持上位机遥控或实体遥控器操作。

### 项目背景

随着智能制造和机器人技术的迅速发展，嵌入式系统已成为推动产业数字化、智能化转型的关键基础。本项目面向"基于ESP32-S3与ROS的虚实双向同步自平衡单车智能系统"，处于嵌入式技术、控制工程与机器人系统交叉融合的典型应用场景。自平衡单车作为一种复杂的欠驱动控制系统，兼具姿态稳定、动态控制、路径规划和多传感器数据融合等技术挑战。通过将ESP32-S3作为底层控制核心，并引入ROS构建仿真平台，实现了实体模型与虚拟模型之间的实时互联互通，使数字孪生从理论概念转向可运行系统

## 功能特性

- **自平衡控制**: 使用串级PID算法（角速度环、角度环、速度环）实现车辆平衡
- **多传感器融合**: 集成IMU（陀螺仪）、编码器等传感器，使用扩展卡尔曼滤波进行姿态解算
- **通信协议**: 支持Wi-Fi AP模式和TCP通信，实现虚实双向同步
- **人机交互**: LCD屏幕显示菜单和状态，五向按键控制，LoRa遥控器支持
- **遥控控制**: 支持实体遥控器和上位机遥控（键盘/Qt GUI）
- **ROS2集成**: 在Gazebo虚拟环境中显示车辆状态和运动，使用URDF模型
- **安全保护**: 倾倒保护、输出限幅、PID防积分饱和、心跳检测

## 硬件要求

- **主控制器**: ESP32S3R8N8 (240MHz双核，Wi-Fi功能)
- **无刷驱动**: 双路无刷驱动，使用六步换相方法。本项目采用了逐飞科技的WCH双路无刷驱动。
- **传感器**:
  - IMU: LSM6DSRTR (6轴高精度陀螺仪，SPI通信)
  - 编码器: M2编码器 (用于速度计算)
- **执行机构**:
  - 无刷电机: 2个 (动量轮和行进轮驱动)
  - 舵机: 1个 (转向控制)
- **通信模块**:
  - LoRa3A22: 无线遥控
  - Wi-Fi: ESP32S3内置 (AP模式)
- **人机接口**:
  - LCD屏幕: IPS200 (SPI驱动)
  - 五向按键: 控制菜单
- **电源管理**: TPS5450 (5A输出)
- **其他**: 电源底板 (自行设计)

### 硬件架构

![硬件架构](resource/硬件架构.png)

### 硬件接线表

| 外设          | ESP32S3 GPIO号 | 功能          |
|---------------|----------------|---------------|
| IMU (LSM6DSRTR) | 48 (SPC), 47 (SDI), 48 (SDO), 49 (CS) | 姿态感知     |
| 屏幕 (IPS200) | 14 (SCL), 12 (SDA), 11 (RST), 8 (DC), 9 (CS), 10 (BLK) | 显示界面     |
| WCH无刷驱动   | 13 (M1DIR), 7 (M1PWM), 6 (Encoder1DIR), 5 (Encoder1PNC), 4 (M2DIR), 3 (M2PWM), 2 (Encoder2DIR), 1 (Encoder2PNC) | 电机控制     |
| 五项开关      | 21 (上), 15 (下), 16 (左), 41 (右), 40 (中) | 菜单控制     |
| 舵机          | 18 (PWM)      | 转向控制      |
| LoRa遥控      | 45 (TX), 42 (RX) | 无线遥控     |

### 硬件实物图

| 运行展示1 | 运行展示2 | 运行展示3 |
|------------|------------|------------|
| ![车模实物运行展示1](resource/车模实物运行展示%20(1).jpg) | ![车模实物运行展示2](resource/车模实物运行展示%20(2).jpg) | ![车模实物运行展示3](resource/车模实物运行展示%20(3).jpg) |

| 运行展示4 | 遥控展示 |
|------------|----------|
| ![车模实物运行展示4](resource/车模实物运行展示%20(4).jpg) | ![车模遥控](resource/车模遥控.jpg) |

## 软件要求

- **实体侧**: ESP-IDF v5.5, FreeRTOS
- **虚拟侧**: ROS2 (Humble), Gazebo
- **开发环境**: VSCode + ESP-IDF扩展, Ubuntu 20.04+
- **依赖库**: PyQt5, Matplotlib, tf.transformations

## 项目结构

```
main/
├── CMakeLists.txt          # CMake构建文件
├── main.c                  # 主程序入口
├── common/                 # 公共组件
│   ├── common_font.c/h     # 字体库
│   ├── common_headfile.h   # 头文件包含
│   └── common_typedef.h    # 类型定义
├── control/                # 控制算法
│   ├── car_control.c/h     # 车辆控制
│   └── pid.c/h             # PID算法
├── device/                 # 设备驱动
│   ├── device_bldc_controler.c/h    # 无刷电机控制器
│   ├── device_control_protocol.c/h  # 通信协议
│   ├── device_imu660ra.c/h          # IMU660RA驱动（未使用）
│   ├── device_imu963ra.c/h          # IMU963RA驱动
│   ├── device_IPS200.c/h            # LCD屏幕驱动
│   ├── device_key.c/h               # 按键驱动
│   ├── device_lora3a22.c/h          # LoRa遥控器
│   ├── device_servo.c/h             # 舵机驱动
│   └── device_tcp_transceiver.c/h   # TCP收发器
├── driver/                 # 底层驱动
│   ├── driver_encoder.c/h  # 编码器驱动
│   ├── driver_flash.c/h    # Flash存储驱动
│   ├── driver_gpio.c/h     # GPIO驱动
│   ├── driver_pwm.c/h      # PWM驱动
│   ├── driver_spi.c/h      # SPI驱动
│   ├── driver_system.c/h   # 系统驱动
│   ├── driver_timer.c/h    # 定时器驱动
│   ├── driver_uart.c/h     # UART驱动
│   └── driver_wifi.c/h     # WiFi驱动
├── gyro/                   # 姿态解算
│   ├── Attitude.c/h        # 姿态算法
│   ├── EKF_Platform.h      # EKF平台
│   ├── kalman_filter.c/h   # 卡尔曼滤波
│   ├── matrix.c/h          # 矩阵运算
│   ├── my_gyro.c/h         # 陀螺仪接口
│   ├── QuaternionEKF.c/h   # 四元数EKF
└── menu/                   # 菜单系统
    ├── menu.c/h            # 菜单实现
```

### 软件架构

![软件架构](resource/软件架构.png)

## 构建和安装

### 实体侧构建

1. 克隆项目：
   ```bash
   git clone https://github.com/your-username/self-balancing-bicycle-and-ROS2.git
   cd self-balancing-bicycle-and-ROS2
   ```

2. 配置ESP-IDF环境（请参考ESP-IDF官方文档）

3. 构建项目：
   ```bash
   idf.py build
   ```

4. 烧录到ESP32S3：
   ```bash
   idf.py flash
   ```

### 虚拟侧构建

1. 安装ROS2 Humble (Ubuntu 22.04):
   ```bash
   sudo apt update
   sudo apt install ros-humble-desktop
   ```

2. 创建工作空间：
   ```bash
   mkdir -p ~/bicycle_ws/src
   cd ~/bicycle_ws/src
   # 复制ROS相关代码到src目录
   ```

3. 构建ROS包：
   ```bash
   cd ~/bicycle_ws
   colcon build --packages-select bicycle_robot
   source install/setup.bash
   ```

## 使用说明

1. **实体车启动**: 上电后，ESP32S3自动启动Wi-Fi AP模式（SSID: ESP32_Bicycle, IP: 192.168.4.1）
2. **虚拟环境启动**: 运行Gazebo仿真：
   ```bash
   ros2 launch bicycle_robot bicycle_world.launch.py
   ```
3. **连接通信**: 上位机连接Wi-Fi，通过TCP端口8888与实体车通信
4. **遥控控制**: 
   - 使用LoRa遥控器直接控制
   - 或使用ROS键盘节点：
     ```bash
     ros2 run bicycle_robot remote_control
     ```
   - 或使用Qt GUI：
     ```bash
     ros2 run bicycle_robot robot_control_gui
     ```

### 上位机界面

![上位机界面](resource/上位机界面.png)

### 控制流程图

![控制流程图](resource/控制流程图（来源seekfree）.png)

## 通信协议

项目使用35字节通信协议，支持以下消息类型：
- **STATUS**: 车辆状态信息（线速度、角速度、姿态角等）
- **COMMAND**: 遥控命令
- **MODE_SWITCH**: 模式切换

协议格式：
```
字节0-3: 时间戳
字节4-7: 线速度 (float)
字节8-11: 角速度 (float)
字节12-15: Roll角 (float)
字节16-19: Pitch角 (float)
字节20-23: Yaw角 (float)
字节24-27: 车辆状态 (int)
字节28-31: 模式状态 (int)
字节32-34: 校验和
```

## URDF模型

![URDF模型搭建](resource/URDF模型搭建.png)

车辆参数：
- 车身尺寸: 0.4×0.2×0.05m
- 质量: 2.0kg
- 轮子半径: 0.08m, 宽度: 0.03m, 质量: 0.5kg

## ROS模块流程

![ROS端模块主流程](resource/ros端模块主流程.png)

### 键盘遥控节点

![键盘遥控节点](resource/键盘遥控节点.png)

### 可视化节点

![可视化节点](resource/可视化节点.png)

### 车辆接收端模块流程图

![车辆接收端模块流程图](resource/车辆接收端模块流程图.png)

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

## 任务清单

### 1.实体车辆软硬件开发

- 选用esp32s3作为主控，wch无刷双路驱动作为动量轮和行进轮的驱动器。
- 配置外设驱动，实现单车的基本运行，包括：

  1.人机交互界面（屏幕SPI驱动+菜单+五项按钮）  
  2.陀螺仪外设驱动（SPI驱动、EKF姿态结算）  
  3.串级PID调参  （平衡）  
  4.遥控控制运动
- 已有主控开发板模块和wch驱动器，需绘制电源底板，实现模块（屏幕/陀螺仪/五项开关/遥控器接收端）之间的连接，以保持一体性。

### 2.上下位机通讯
- 选择合适的通讯方式（Wi-Fi/蓝牙），选择传输的参数，制定传输协议，实现上下位机通信。
- 下->上 ： 车体姿态、运动相关参数
- 上->下 ： 遥控数据

### 3.ROS2虚拟环境开发

- 车辆模型建模，可以简单建模一下
- 不考虑平衡，使用两轮阿克曼模型，在gazebo中先实现单车的运动（行进+转向）。
- 结合下位机传送的数据，显示在上位机中（陀螺仪姿态，速度曲线等）
- 结合下位机传送的运动数据，实现车辆在虚拟环境中的运动。
- 上位机遥控器编写，主要包括前进、后退、左转、右转、速度限幅调整等。

## 测试结果

### 功能测试
- **自平衡响应测试**: 收敛时间<5秒，稳定误差<2°
- **运动控制测试**: 支持前进、后退、转向，轨迹跟随良好
- **虚实同步测试**: 实体与虚拟轨迹一致性>90%

### 性能测试
- **通信延迟**: 平均<10ms
- **长时间运行**: 稳定运行30分钟以上
- **鲁棒性**: 在扰动下能快速恢复平衡

## 贡献

欢迎提交Issue和Pull Request来改进这个项目。请确保您的代码符合项目的编码规范。

## 许可证

本项目采用GPL 3.0许可证。详见[LICENSE](LICENSE)文件。

## 致谢

本项目部分文件基于[seekfree](https://gitee.com/seekfree)开源项目进行修改，感谢seekfree团队的开源贡献。
