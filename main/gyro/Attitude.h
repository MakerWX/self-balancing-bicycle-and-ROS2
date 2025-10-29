#ifndef CODE_ATTITUDE_H_
#define CODE_ATTITUDE_H_
#include "common_typedef.h"
#include "my_gyro.h"
#include "device_imu963ra.h"
#include "QuaternionEKF.h"
#include "kalman_filter.h"
// #include "matrix.h"
// #include "EKF_Platform.h"
void Attitude_Init(void); //attitude init
void Attitude_Calculate(void);  //attitude calculate

extern float gyroscope[3];
extern float gyroscopeOffset[3];
#endif /* CODE_ATTITUDE_H_ */
