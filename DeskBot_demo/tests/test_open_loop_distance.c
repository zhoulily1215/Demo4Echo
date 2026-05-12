#include "common/gpio_manager/motor_control.h"
#include "common/gpio_manager/encoder.h"
#include <unistd.h>
#include <stdio.h>

#define WHEEL_CIRCUMFERENCE_CM 6.283f   // 轮子周长，单位 cm

int main() {
    motor_init();
    encoder_init();

    encoder_reset_left();
    encoder_reset_right();

    printf("Moving forward at 50%% speed for 3 seconds...\n");
    motor_set(MOTOR_LEFT, 50, DIR_FORWARD);
    motor_set(MOTOR_RIGHT, 50, DIR_FORWARD);
    sleep(3);
    motor_set(MOTOR_LEFT, 0, DIR_STOP);
    motor_set(MOTOR_RIGHT, 0, DIR_STOP);
    printf("Stop command executed\n");

    int left_ticks = encoder_get_left_count();
    int right_ticks = encoder_get_right_count();
    printf("Left pulses: %d, Right pulses: %d\n", left_ticks, right_ticks);

    float real_cm;
    printf("Enter actual distance traveled (cm): ");
    scanf("%f", &real_cm);

    float avg_pulses = (left_ticks + right_ticks) / 2.0f;
    float recommended_ppr = (avg_pulses / real_cm) * WHEEL_CIRCUMFERENCE_CM;
    printf("Recommended PULSES_PER_REV = %.0f\n", recommended_ppr);

    encoder_cleanup();
    motor_cleanup();
    return 0;
}