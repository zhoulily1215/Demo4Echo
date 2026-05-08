#ifndef ENCODER_H
#define ENCODER_H

#ifdef __cplusplus
extern "C" {
#endif

int encoder_init(void);
void encoder_cleanup(void);
int encoder_get_left_count(void);
int encoder_get_right_count(void);
void encoder_reset_left(void);
void encoder_reset_right(void);

#ifdef __cplusplus
}
#endif

#endif