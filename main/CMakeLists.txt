idf_component_register(
    SRCS "main.c"
    "device/device_imu963ra.c"
    "device/device_bldc_controler.c"
    "device/device_IPS200.c"
    "driver/driver_spi.c"
    "driver/driver_gpio.c"
    "driver/driver_system.c"
    "driver/driver_timer.c"
    "driver/driver_pwm.c"
    "driver/driver_flash.c"


    "common/common_font.c"
    "gyro/Attitude.c"
    "gyro/kalman_filter.c"
    "gyro/matrix.c"
    "gyro/my_gyro.c"
    "gyro/QuaternionEKF.c"
    INCLUDE_DIRS "." "./common" "./device""./driver""./gyro")
