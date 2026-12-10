#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define TICKS 1000
#define PERIOD_US 1000

typedef enum {
    MODE_NAIVE_USLEEP = 0, /* [Before] Relative usleep(1000) every cycle */
    MODE_ABS_USLEEP   = 1, /* [After 1] Target timestamp (next_tick += period) */
    MODE_ABS_HYBRID   = 2  /* [After 2] Absolute sleep + short busy-wait finish */
} LoopMode;

static int64_t now_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000LL;
}

static int cmp_i64(const void *a, const void *b) {
    int64_t x = *(const int64_t *)a;
    int64_t y = *(const int64_t *)b;
    return (x > y) - (x < y);
}

static void run_benchmark(const char *label, LoopMode mode) {
    const int64_t spin_margin_us = 400; /* Wake up early, then busy-wait last 400 us */
    int64_t jitters[TICKS];
    int64_t start = now_us();
    int64_t prev = start;
    int64_t next_tick = start;
    int64_t jitter_sum = 0;
    int overruns = 0;

    for (int i = 0; i < TICKS; i++) {
        if (mode == MODE_NAIVE_USLEEP) {
            usleep((useconds_t)PERIOD_US);
        } else {
            next_tick += PERIOD_US;
            int64_t rem = next_tick - now_us();

            if (mode == MODE_ABS_USLEEP) {
                if (rem > 0) {
                    usleep((useconds_t)rem);
                }
            } else { /* MODE_ABS_HYBRID */
                if (rem > spin_margin_us) {
                    usleep((useconds_t)(rem - spin_margin_us));
                }
                while (now_us() < next_tick) {
                    /* Busy-wait for microsecond-level wake-up precision */
                }
            }
        }

        int64_t cur = now_us();
        int64_t dt = cur - prev;
        int64_t jitter = (dt > PERIOD_US) ? (dt - PERIOD_US) : (PERIOD_US - dt);

        jitters[i] = jitter;
        jitter_sum += jitter;
        if (dt > PERIOD_US * 2) {
            overruns++;
        }
        prev = cur;
    }

    int64_t total_us = now_us() - start;
    int64_t expected_us = (int64_t)TICKS * PERIOD_US;
    double drift_ms = (double)(total_us - expected_us) / 1000.0;
    double avg_us = (double)jitter_sum / (double)TICKS;

    qsort(jitters, TICKS, sizeof(int64_t), cmp_i64);
    int64_t p50 = jitters[TICKS / 2];
    int64_t p99 = jitters[(TICKS * 99) / 100];
    int64_t max_j = jitters[TICKS - 1];

    printf("=== %s ===\n", label);
    printf("  Total   : %7.2f ms  (drift: %+7.2f ms)\n",
           (double)total_us / 1000.0, drift_ms);
    printf("  Jitter  : avg %5.1f us | p50 %4lld us | p99 %4lld us | max %4lld us\n",
           avg_us, (long long)p50, (long long)p99, (long long)max_j);
    printf("  Overruns (>2ms): %d\n\n", overruns);
}

int main(void) {
    printf("1 kHz Real-Time Loop Timing Benchmark (%d ticks, target = %.1f ms)\n\n",
           TICKS, (double)(TICKS * PERIOD_US) / 1000.0);

    run_benchmark("[Before] Naive usleep(1000)", MODE_NAIVE_USLEEP);
    run_benchmark("[After 1] Absolute-time usleep", MODE_ABS_USLEEP);
    run_benchmark("[After 2] Absolute-time Hybrid (sleep + 400us spin)", MODE_ABS_HYBRID);

    return 0;
}
