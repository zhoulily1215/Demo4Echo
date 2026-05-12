// test_encoder_interrupt.c
#include "common/gpio_manager/encoder.h"
#include <stdio.h>
#include <unistd.h>

int main() {
    printf("Initializing encoder with interrupt mode...\n");
    if (encoder_init() != 0) {
        printf("encoder_init failed\n");
        return -1;
    }

    printf("Encoder initialized. Rotate wheels manually.\n");
    printf("Press Ctrl+C to stop.\n\n");

    // 循环打印脉冲计数，每秒一次
    for (int i = 0; i < 60; i++) {  // 运行60秒，可根据需要调整
        int left = encoder_get_left_count();
        int right = encoder_get_right_count();
        printf("L=%6d  R=%6d\n", left, right);
        sleep(1);
    }

    encoder_cleanup();
    printf("Test finished.\n");
    return 0;
}