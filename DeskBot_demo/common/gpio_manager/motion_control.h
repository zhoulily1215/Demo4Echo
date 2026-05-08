#ifndef MOTION_CONTROL_H
#define MOTION_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

// 物理参数（请根据实际校准）
#define WHEEL_CIRCUMFERENCE_CM  6.283f   // 轮子周长 = π * 直径(2cm)
#define PULSES_PER_REV          2750      // 编码器每转脉冲数（需校准）
#define PULSE_TO_CM             (WHEEL_CIRCUMFERENCE_CM / PULSES_PER_REV)
#define WHEEL_BASE_CM           5.7f     // 左右轮中心距（请实际测量）

int motion_control_init(void);
void motion_control_stop(void);
void motion_set_target(float distance_cm, float angle_deg);

#ifdef __cplusplus
}
#endif

#endif