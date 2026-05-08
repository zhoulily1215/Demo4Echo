#include "pid_controller.h"

void pid_init(PIDController *pid, float kp, float ki, float kd,
              float out_min, float out_max, float integral_limit) {
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
    pid->out_min = out_min;
    pid->out_max = out_max;
    pid->integral_limit = integral_limit;
}

void pid_reset(PIDController *pid) {
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
}

float pid_update(PIDController *pid, float target, float current, float dt) {
    float error = target - current;
    pid->integral += error * dt;
    if (pid->integral > pid->integral_limit) pid->integral = pid->integral_limit;
    if (pid->integral < -pid->integral_limit) pid->integral = -pid->integral_limit;
    float derivative = (error - pid->prev_error) / dt;
    float output = pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;
    if (output > pid->out_max) output = pid->out_max;
    if (output < pid->out_min) output = pid->out_min;
    pid->prev_error = error;
    return output;
}