#define _GNU_SOURCE

#include "motor_control.h"
#include <gpiod.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <unistd.h>

// 引脚偏移（gpiochip1 内的 line 编号）
// 请根据你的 gpioinfo 输出确认
#define PIN_DIR_LEFT    3   // GPIO1_A3
#define PIN_PWM_LEFT    4   // GPIO1_A4
#define PIN_DIR_RIGHT   0   // GPIO1_A0
#define PIN_PWM_RIGHT   1   // GPIO1_A1


// PWM 频率 100Hz，周期 10ms
#define PWM_PERIOD_NS   10000000

static struct gpiod_chip *chip = NULL;
static struct gpiod_line *line_dir_left = NULL;
static struct gpiod_line *line_pwm_left = NULL;
static struct gpiod_line *line_dir_right = NULL;
static struct gpiod_line *line_pwm_right = NULL;

static volatile int running = 1;
static pthread_t pwm_left_thread, pwm_right_thread;

static volatile int speed_left = 0;
static volatile int dir_left = DIR_STOP;
static volatile int speed_right = 0;
static volatile int dir_right = DIR_STOP;

// 左电机 PWM 线程
static void *pwm_left_thread_func(void *arg) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    while (running) {
        ts.tv_nsec += PWM_PERIOD_NS;
        if (ts.tv_nsec >= 1000000000) {
            ts.tv_sec++;
            ts.tv_nsec -= 1000000000;
        }
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL);

        int spd = speed_left;
        int dir = dir_left;

        if (dir == DIR_STOP || spd == 0) {
            gpiod_line_set_value(line_pwm_left, 0);
            gpiod_line_set_value(line_dir_left, 0);
            continue;
        }

        gpiod_line_set_value(line_dir_left, dir);

        if (spd == 100) {
            gpiod_line_set_value(line_pwm_left, 1);
        } else {
            int64_t high_ns = (int64_t)PWM_PERIOD_NS * spd / 100;
            int64_t low_ns  = PWM_PERIOD_NS - high_ns;
            gpiod_line_set_value(line_pwm_left, 1);
            struct timespec sleep_high = { .tv_sec = high_ns / 1000000000, .tv_nsec = high_ns % 1000000000 };
            nanosleep(&sleep_high, NULL);
            gpiod_line_set_value(line_pwm_left, 0);
            struct timespec sleep_low = { .tv_sec = low_ns / 1000000000, .tv_nsec = low_ns % 1000000000 };
            nanosleep(&sleep_low, NULL);
        }
    }
    return NULL;
}

// 右电机 PWM 线程
static void *pwm_right_thread_func(void *arg) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    while (running) {
        ts.tv_nsec += PWM_PERIOD_NS;
        if (ts.tv_nsec >= 1000000000) {
            ts.tv_sec++;
            ts.tv_nsec -= 1000000000;
        }
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL);

        int spd = speed_right;
        int dir = dir_right;

        if (dir == DIR_STOP || spd == 0) {
            gpiod_line_set_value(line_pwm_right, 0);
            gpiod_line_set_value(line_dir_right, 0);
            continue;
        }

        gpiod_line_set_value(line_dir_right, dir);

        if (spd == 100) {
            gpiod_line_set_value(line_pwm_right, 1);
        } else {
            int64_t high_ns = (int64_t)PWM_PERIOD_NS * spd / 100;
            int64_t low_ns  = PWM_PERIOD_NS - high_ns;
            gpiod_line_set_value(line_pwm_right, 1);
            struct timespec sleep_high = { .tv_sec = high_ns / 1000000000, .tv_nsec = high_ns % 1000000000 };
            nanosleep(&sleep_high, NULL);
            gpiod_line_set_value(line_pwm_right, 0);
            struct timespec sleep_low = { .tv_sec = low_ns / 1000000000, .tv_nsec = low_ns % 1000000000 };
            nanosleep(&sleep_low, NULL);
        }
    }
    return NULL;
}

int motor_init(void) {
    chip = gpiod_chip_open_by_number(1); // gpiochip1
    if (!chip) {
        perror("gpiod_chip_open_by_number");
        return -1;
    }

    line_dir_left = gpiod_chip_get_line(chip, PIN_DIR_LEFT);
    line_pwm_left = gpiod_chip_get_line(chip, PIN_PWM_LEFT);
    line_dir_right = gpiod_chip_get_line(chip, PIN_DIR_RIGHT);
    line_pwm_right = gpiod_chip_get_line(chip, PIN_PWM_RIGHT);
    if (!line_dir_left || !line_pwm_left || !line_dir_right || !line_pwm_right) {
        fprintf(stderr, "Failed to get motor GPIO lines\n");
        return -1;
    }

    // 请求输出模式，初始值 0
    if (gpiod_line_request_output(line_dir_left, "dir-left", 0) < 0 ||
        gpiod_line_request_output(line_pwm_left, "pwm-left", 0) < 0 ||
        gpiod_line_request_output(line_dir_right, "dir-right", 0) < 0 ||
        gpiod_line_request_output(line_pwm_right, "pwm-right", 0) < 0) {
        perror("gpiod_line_request_output");
        return -1;
    }

    running = 1;
    if (pthread_create(&pwm_left_thread, NULL, pwm_left_thread_func, NULL) != 0 ||
        pthread_create(&pwm_right_thread, NULL, pwm_right_thread_func, NULL) != 0) {
        perror("pthread_create");
        return -1;
    }

    // 设置实时优先级（可选）
    struct sched_param param = { .sched_priority = 80 };
    pthread_setschedparam(pwm_left_thread, SCHED_FIFO, &param);
    pthread_setschedparam(pwm_right_thread, SCHED_FIFO, &param);

    return 0;
}

void motor_set(int motor, int speed, int direction) {
    if (speed < 0) speed = 0;
    if (speed > 100) speed = 100;
    if (direction < -1) direction = -1;
    if (direction > 1) direction = 1;

    // 速度补偿
    if (motor == MOTOR_LEFT) {
        speed = (int)(speed *0.6);
    }

    if (motor == MOTOR_LEFT) {
        speed_left = speed;
        dir_left = direction;
    } else {
        speed_right = speed;
        dir_right = direction;
    }
}

void motor_cleanup(void) {
    running = 0;
    pthread_join(pwm_left_thread, NULL);
    pthread_join(pwm_right_thread, NULL);

    if (line_dir_left) gpiod_line_set_value(line_dir_left, 0);
    if (line_pwm_left) gpiod_line_set_value(line_pwm_left, 0);
    if (line_dir_right) gpiod_line_set_value(line_dir_right, 0);
    if (line_pwm_right) gpiod_line_set_value(line_pwm_right, 0);

    if (line_dir_left) gpiod_line_release(line_dir_left);
    if (line_pwm_left) gpiod_line_release(line_pwm_left);
    if (line_dir_right) gpiod_line_release(line_dir_right);
    if (line_pwm_right) gpiod_line_release(line_pwm_right);
    if (chip) gpiod_chip_close(chip);
}