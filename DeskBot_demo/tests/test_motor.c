#include "common/gpio_manager/motor_control.h"
#include <unistd.h>
#include <stdio.h>

int main() {
    printf("Motor test start\n");

    if (motor_init() != 0) {
        printf("motor_init failed\n");
        return -1;
    }

    // 测试左电机：正转 50% 速度，2秒
    printf("Left motor forward 50%%\n");
    motor_set(MOTOR_LEFT, 50, DIR_FORWARD);
    sleep(2);
    motor_set(MOTOR_LEFT, 0, DIR_STOP);

    // 测试左电机：反转 80% 速度，2秒
    printf("Left motor backward 80%%\n");
    motor_set(MOTOR_LEFT, 80, DIR_BACKWARD);
    sleep(2);
    motor_set(MOTOR_LEFT, 0, DIR_STOP);

    // 测试右电机：正转 60% 速度，2秒
    printf("Right motor forward 60%%\n");
    motor_set(MOTOR_RIGHT, 60, DIR_FORWARD);
    sleep(2);
    motor_set(MOTOR_RIGHT, 0, DIR_STOP);

    // 测试右电机：反转 90% 速度，2秒
    printf("Right motor backward 90%%\n");
    motor_set(MOTOR_RIGHT, 90, DIR_BACKWARD);
    sleep(2);
    motor_set(MOTOR_RIGHT, 0, DIR_STOP);

    motor_cleanup();
    printf("Test finished\n");
    return 0;
}