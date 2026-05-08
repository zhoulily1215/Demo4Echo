#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

typedef struct {
    float kp, ki, kd;
    float integral;
    float prev_error;
    float out_min, out_max;
    float integral_limit;
} PIDController;

void pid_init(PIDController *pid, float kp, float ki, float kd,
              float out_min, float out_max, float integral_limit);
void pid_reset(PIDController *pid);
float pid_update(PIDController *pid, float target, float current, float dt);

#endif