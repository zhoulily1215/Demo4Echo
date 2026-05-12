#include "common/gpio_manager/motor_control.h"
#include "common/gpio_manager/encoder.h"
#include <unistd.h>
#include <stdio.h>

int main() {
    if (motor_init() != 0) {
        printf("motor_init failed\n");
        return -1;
    }
    if (encoder_init() != 0) {
        printf("encoder_init failed\n");
        return -1;
    }

    encoder_reset_left();
    encoder_reset_right();

    // 测试左电机正转
    printf("Left motor forward 50%% for 3 seconds...\n");
    motor_set(MOTOR_LEFT, 50, DIR_FORWARD);
    for (int i = 0; i < 3; i++) {
        sleep(1);
        printf("L=%d R=%d\n", encoder_get_left_count(), encoder_get_right_count());
    }
    motor_set(MOTOR_LEFT, 0, DIR_STOP);
    sleep(1);
    printf("After stop: L=%d R=%d\n\n", encoder_get_left_count(), encoder_get_right_count());

    // 测试右电机反转（可根据需要改为正转）
    encoder_reset_left();
    encoder_reset_right();
    printf("Right motor backward 50%% for 3 seconds...\n");
    motor_set(MOTOR_RIGHT, 50, DIR_BACKWARD);
    for (int i = 0; i < 3; i++) {
        sleep(1);
        printf("L=%d R=%d\n", encoder_get_left_count(), encoder_get_right_count());
    }
    motor_set(MOTOR_RIGHT, 0, DIR_STOP);
    sleep(1);
    printf("After stop: L=%d R=%d\n\n", encoder_get_left_count(), encoder_get_right_count());

    // 测试双电机同时正转
    encoder_reset_left();
    encoder_reset_right();
    printf("Both motors forward 50%% for 3 seconds...\n");
    motor_set(MOTOR_LEFT, 50, DIR_FORWARD);
    motor_set(MOTOR_RIGHT, 50, DIR_FORWARD);
    for (int i = 0; i < 3; i++) {
        sleep(1);
        printf("L=%d R=%d\n", encoder_get_left_count(), encoder_get_right_count());
    }
    motor_set(MOTOR_LEFT, 0, DIR_STOP);
    motor_set(MOTOR_RIGHT, 0, DIR_STOP);
    printf("Final: L=%d R=%d\n", encoder_get_left_count(), encoder_get_right_count());

    encoder_cleanup();
    motor_cleanup();
    return 0;
}