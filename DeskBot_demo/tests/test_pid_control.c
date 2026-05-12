#include "common/gpio_manager/motion_control.h"
#include "common/gpio_manager/motor_control.h"
#include "common/gpio_manager/encoder.h"
#include <unistd.h>
#include <stdio.h>

int main() {
    motor_init();
    encoder_init();
    motion_control_init();

    printf("Moving forward 15 cm...\n");
    motion_set_target(15.0f, 0.0f);

    // 等待运动完成（实际可用循环检查状态）
    sleep(5);

    int left_ticks = encoder_get_left_count();
    int right_ticks = encoder_get_right_count();
    float left_dist = left_ticks * PULSE_TO_CM;
    float right_dist = right_ticks * PULSE_TO_CM;
    float avg_dist = (left_dist + right_dist) / 2.0f;

    printf("Left pulses: %d, Right pulses: %d\n", left_ticks, right_ticks);
    printf("Estimated distance: %.1f cm\n", avg_dist);

    motion_control_stop();
    encoder_cleanup();
    motor_cleanup();
    return 0;
}