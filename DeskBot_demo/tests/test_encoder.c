#include "common/gpio_manager/encoder.h"
#include <stdio.h>
#include <unistd.h>

int main() {
    encoder_init();
    for (int i = 0; i < 30; i++) {
        printf("L=%d R=%d\n", encoder_get_left_count(), encoder_get_right_count());
        sleep(1);
    }
    encoder_cleanup();
    return 0;
}