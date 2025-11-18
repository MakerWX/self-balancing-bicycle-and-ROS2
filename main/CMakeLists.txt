idf_component_register(
    SRCS "main.c"
    "device/device_imu963ra.c"
    "device/device_bldc_controler.c"
    "device/device_IPS200.c"
    "device/device_key.c"
    "device/device_lora3a22.c"
    "device/device_servo.c"
    "device/device_control_protocol.c"
    "device/device_tcp_transceiver.c"

    "driver/driver_spi.c"
    "driver/driver_gpio.c"
    "driver/driver_system.c"
    "driver/driver_timer.c"
    "driver/driver_pwm.c"
    "driver/driver_flash.c"
    "driver/driver_encoder.c"
    "driver/driver_uart.c"
    "driver/driver_wifi.c"

    "common/common_font.c"

    "gyro/Attitude.c"
    "gyro/kalman_filter.c"
    "gyro/matrix.c"
    "gyro/my_gyro.c"
    "gyro/QuaternionEKF.c"

    "menu/menu.c"

    "control/car_control.c"
    "control/pid.c"
    INCLUDE_DIRS "." "./common" "./device""./driver""./gyro""./menu""./control")
