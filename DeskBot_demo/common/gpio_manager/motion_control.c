#define _GNU_SOURCE

#include "motion_control.h"
#include "encoder.h"
#include "motor_control.h"
#include "pid_controller.h"
#include <pthread.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

static int running = 0;
static pthread_t control_thread;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static volatile int active = 0;
static volatile float target_dist = 0, target_angle = 0;
static PIDController pid_dist, pid_angle;

static void *control_loop(void *arg) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    const float dt = 0.02f; // 20ms

    while (running) {
        ts.tv_nsec += (long)(dt * 1e9);
        if (ts.tv_nsec >= 1000000000) {
            ts.tv_sec++;
            ts.tv_nsec -= 1000000000;
        }
        clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, NULL);

        int left_ticks = encoder_get_left_count();
        int right_ticks = encoder_get_right_count();
        float left_dist = left_ticks * PULSE_TO_CM;
        float right_dist = right_ticks * PULSE_TO_CM;
        float current_dist = (left_dist + right_dist) / 2.0f;
        float current_angle = (right_dist - left_dist) / WHEEL_BASE_CM * (180.0f / M_PI);

        pthread_mutex_lock(&mutex);
        int is_active = active;
        float t_dist = target_dist;
        float t_angle = target_angle;
        pthread_mutex_unlock(&mutex);

        if (!is_active) {
            motor_set(MOTOR_LEFT, 0, DIR_STOP);
            motor_set(MOTOR_RIGHT, 0, DIR_STOP);
            continue;
        }

        float base_speed = pid_update(&pid_dist, t_dist, current_dist, dt);
        if (base_speed > 100) base_speed = 100;
        if (base_speed < -100) base_speed = -100;

        float angle_correction = pid_update(&pid_angle, t_angle, current_angle, dt);
        if (angle_correction > 50) angle_correction = 50;
        if (angle_correction < -50) angle_correction = -50;

        float left_speed = base_speed - angle_correction;
        float right_speed = base_speed + angle_correction;
        if (left_speed > 100) left_speed = 100;
        if (left_speed < -100) left_speed = -100;
        if (right_speed > 100) right_speed = 100;
        if (right_speed < -100) right_speed = -100;

        int left_dir = (left_speed >= 0) ? DIR_FORWARD : DIR_BACKWARD;
        int right_dir = (right_speed >= 0) ? DIR_FORWARD : DIR_BACKWARD;
        motor_set(MOTOR_LEFT, (int)fabs(left_speed), left_dir);
        motor_set(MOTOR_RIGHT, (int)fabs(right_speed), right_dir);

        // 判断是否到达目标
        if (fabs(t_dist - current_dist) < 0.5f && fabs(t_angle - current_angle) < 20.0f) {
            pthread_mutex_lock(&mutex);
            active = 0;
            pthread_mutex_unlock(&mutex);
            motor_set(MOTOR_LEFT, 0, DIR_STOP);
            motor_set(MOTOR_RIGHT, 0, DIR_STOP);
            printf("Motion complete: dist=%.1f cm, angle=%.1f deg\n", current_dist, current_angle);
        }
    }
    return NULL;
}

int motion_control_init(void) {
    // 先使用比例控制，后续可调
    pid_init(&pid_dist, 0.8f, 0.0f, 0.0f, -100.0f, 100.0f, 0.0f);
    pid_init(&pid_angle, 0.6f, 0.0f, 0.0f, -50.0f, 50.0f, 0.0f);
    running = 1;
    if (pthread_create(&control_thread, NULL, control_loop, NULL) != 0) {
        perror("pthread_create");
        return -1;
    }
    return 0;
}

void motion_control_stop(void) {
    running = 0;
    pthread_join(control_thread, NULL);
}

void motion_set_target(float distance_cm, float angle_deg) {
    pthread_mutex_lock(&mutex);
    target_dist = distance_cm;
    target_angle = angle_deg;
    encoder_reset_left();
    encoder_reset_right();
    pid_reset(&pid_dist);
    pid_reset(&pid_angle);
    active = 1;
    pthread_mutex_unlock(&mutex);
}