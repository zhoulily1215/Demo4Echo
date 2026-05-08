#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

#define MOTOR_LEFT  0
#define MOTOR_RIGHT 1

// 方向定义
#define DIR_FORWARD  1
#define DIR_BACKWARD 0
#define DIR_STOP     -1

// 初始化电机控制（打开 GPIO 芯片、请求引脚、启动 PWM 线程）
int motor_init(void);

// 设置指定电机的速度（0~100）和方向
void motor_set(int motor, int speed, int direction);

// 停止所有电机并释放资源
void motor_cleanup(void);

#ifdef __cplusplus
}
#endif

#endif