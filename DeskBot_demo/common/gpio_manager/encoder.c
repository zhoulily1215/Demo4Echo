#define _GNU_SOURCE
#include "encoder.h"
#include <gpiod.h>
#include <pthread.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/epoll.h>
#include <unistd.h>

// 引脚偏移（gpiochip1 内的 line 编号）
#define LEFT_ENC_A    2   // GPIO1_A2
#define LEFT_ENC_B    8   // GPIO1_B0
#define RIGHT_ENC_A   9   // GPIO1_B1
#define RIGHT_ENC_B   10  // GPIO1_B2

static struct gpiod_chip *chip = NULL;
static struct gpiod_line *line_la = NULL, *line_lb = NULL;
static struct gpiod_line *line_ra = NULL, *line_rb = NULL;

static atomic_int left_count = 0;
static atomic_int right_count = 0;

static int epoll_fd = -1;
static int running = 1;
static pthread_t event_thread;

// 事件处理函数（已修正方向：正转时计数增加）
static void handle_event(struct gpiod_line *line, struct gpiod_line_event *event) {
    if (line == line_la) {
        int b_val = gpiod_line_get_value(line_lb);
        if (event->event_type == GPIOD_LINE_EVENT_RISING_EDGE) {
            if (b_val)
                atomic_fetch_sub(&left_count, 1);   // 原为 add，现改为 sub
            else
                atomic_fetch_add(&left_count, 1);   // 原为 sub，现改为 add
        } else if (event->event_type == GPIOD_LINE_EVENT_FALLING_EDGE) {
            if (b_val)
                atomic_fetch_add(&left_count, 1);   // 原为 sub，现改为 add
            else
                atomic_fetch_sub(&left_count, 1);   // 原为 add，现改为 sub
        }
    } else if (line == line_ra) {
        int b_val = gpiod_line_get_value(line_rb);
        if (event->event_type == GPIOD_LINE_EVENT_RISING_EDGE) {
            if (b_val)
                atomic_fetch_sub(&right_count, 1);  // 原为 add
            else
                atomic_fetch_add(&right_count, 1);  // 原为 sub
        } else if (event->event_type == GPIOD_LINE_EVENT_FALLING_EDGE) {
            if (b_val)
                atomic_fetch_add(&right_count, 1);  // 原为 sub
            else
                atomic_fetch_sub(&right_count, 1);  // 原为 add
        }
    }
}

static void *event_loop_thread(void *arg) {
    struct epoll_event events[2];
    while (running) {
        int nfds = epoll_wait(epoll_fd, events, 2, -1);
        if (nfds == -1) {
            if (errno == EINTR) continue;
            perror("epoll_wait");
            break;
        }
        for (int i = 0; i < nfds; i++) {
            struct gpiod_line *line = (struct gpiod_line *)events[i].data.ptr;
            struct gpiod_line_event event;
            if (gpiod_line_event_read(line, &event) == 0) {
                handle_event(line, &event);
            } else {
                perror("gpiod_line_event_read");
            }
        }
    }
    return NULL;
}

int encoder_init(void) {
    chip = gpiod_chip_open_by_number(1);
    if (!chip) return -1;

    line_la = gpiod_chip_get_line(chip, LEFT_ENC_A);
    line_lb = gpiod_chip_get_line(chip, LEFT_ENC_B);
    line_ra = gpiod_chip_get_line(chip, RIGHT_ENC_A);
    line_rb = gpiod_chip_get_line(chip, RIGHT_ENC_B);
    if (!line_la || !line_lb || !line_ra || !line_rb) {
        fprintf(stderr, "Failed to get encoder lines\n");
        return -1;
    }

    if (gpiod_line_request_input(line_lb, "enc-lb") < 0 ||
        gpiod_line_request_input(line_rb, "enc-rb") < 0) {
        perror("gpiod_line_request_input for B phases");
        return -1;
    }

    if (gpiod_line_request_both_edges_events(line_la, "enc-la-event") < 0 ||
        gpiod_line_request_both_edges_events(line_ra, "enc-ra-event") < 0) {
        perror("gpiod_line_request_both_edges_events");
        return -1;
    }

    int fd_la = gpiod_line_event_get_fd(line_la);
    int fd_ra = gpiod_line_event_get_fd(line_ra);
    if (fd_la < 0 || fd_ra < 0) return -1;

    epoll_fd = epoll_create1(0);
    if (epoll_fd == -1) return -1;

    struct epoll_event ev;
    ev.events = EPOLLIN;
    ev.data.ptr = line_la;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, fd_la, &ev) == -1) return -1;
    ev.data.ptr = line_ra;
    if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, fd_ra, &ev) == -1) return -1;

    running = 1;
    if (pthread_create(&event_thread, NULL, event_loop_thread, NULL) != 0) {
        perror("pthread_create");
        return -1;
    }

    return 0;
}

void encoder_cleanup(void) {
    running = 0;
    if (event_thread) pthread_join(event_thread, NULL);
    if (epoll_fd != -1) close(epoll_fd);
    if (line_la) gpiod_line_release(line_la);
    if (line_lb) gpiod_line_release(line_lb);
    if (line_ra) gpiod_line_release(line_ra);
    if (line_rb) gpiod_line_release(line_rb);
    if (chip) gpiod_chip_close(chip);
}

int encoder_get_left_count(void) { return atomic_load(&left_count); }
int encoder_get_right_count(void) { return atomic_load(&right_count); }
void encoder_reset_left(void) { atomic_store(&left_count, 0); }
void encoder_reset_right(void) { atomic_store(&right_count, 0); }