#include "Attitude.h"
#include "QuaternionEKF.h"

//==================================================================================================
#define gyroscope_threshold 5
//--------------------------------------------------------------------------------------
float gyroscopeOffset[3] = {0.0f, 0.0f, 0.0f};    //gyro
float gyroscope[3] ={0.0f,0.0f,0.0f};                   //gyro
float accelerometer[3] = {0.0f, 0.0f, 0.0f};    //acc
//--------------------------------------------------------------------------------------
//===================================================================================================

void Attitude_Init(void)
{
    IMU_QuaternionEKF_Init(100, 0.0001, 10000000, 0.9996, 0.001f,0); //ekf初始化
    eulerAngle.roll_offset = 0;
    //===========================================================================================

    gyroscopeOffset[0]=7;
    gyroscopeOffset[1]=6;
    gyroscopeOffset[2]=-5;
    //=============================================================================================

}

#define cheat_define 0.002 //0.0008
void Attitude_Calculate(void)
{
    // replace this with actual gyroscope data in degrees/s
    imu963ra_get_acc();
    imu963ra_get_gyro();
    //imu963ra_get_mag();
    //要进行角度切换 具体角度单位请看下面的注释
    gyroscope[0]= imu963ra_gyro_transition(gyro_gyro_x-gyroscopeOffset[0])* 0.0174533f;
    gyroscope[1]= imu963ra_gyro_transition(gyro_gyro_y-gyroscopeOffset[1])* 0.0174533f;
    gyroscope[2]= imu963ra_gyro_transition(gyro_gyro_z-gyroscopeOffset[2])* 0.0174533f;
    accelerometer[0]=imu963ra_acc_transition(gyro_acc_x);
    accelerometer[1]=imu963ra_acc_transition(gyro_acc_y);
    accelerometer[2]=imu963ra_acc_transition(gyro_acc_z);
    //=================================================================
//    gyroscope[0]-= gyroscopeOffset[0];
//    gyroscope[1]-= gyroscopeOffset[1];
//    gyroscope[2]-= gyroscopeOffset[2];


    //===============================================================================
    if(fabsf(gyroscope[0])<cheat_define) gyroscope[0]=0;
    if(fabsf(gyroscope[1])<cheat_define) gyroscope[1]=0;
    if(fabsf(gyroscope[2])<2*cheat_define) gyroscope[2]=0;

//===================================================================================================
    IMU_QuaternionEKF_Update(gyroscope[0],gyroscope[1],gyroscope[2],accelerometer[0],accelerometer[1],accelerometer[2]);
//    printf("%f,%f,%f\n",  QEKF_INS.Roll,QEKF_INS.Gyro[0],QEKF_INS.Gyro[2]);


    eulerAngle.pitch = QEKF_INS.Pitch;
    eulerAngle.yaw = 360-QEKF_INS.Yaw;
    eulerAngle.roll =-(-eulerAngle.roll_offset+ QEKF_INS.Roll);
//    LowPassFilter_operator(&lpf_roll,eulerAngle.roll);

    icm_data.gyro_x= QEKF_INS.Gyro[0];
    icm_data.gyro_y = QEKF_INS.Gyro[1];
    icm_data.gyro_z = QEKF_INS.Gyro[2];

    icm_data.acc_x =QEKF_INS.Accel[0];
    icm_data.acc_y =QEKF_INS.Accel[1];
    icm_data.acc_z =QEKF_INS.Accel[2];
}
