#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

/* Returns monotonic timestamp in microseconds (us). */
static int64_t now_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (int64_t)ts.tv_sec * 1000000LL + ts.tv_nsec / 1000LL;
}

/* [Before] Naive periodic loop using relative usleep(1000).
 * Wake-up overhead and loop execution time accumulate every tick (drift). */
static void run_naive_usleep(int ticks, int64_t period_us) {
    int64_t start = now_us();
    int64_t prev = start;
    int64_t max_jitter = 0;
    int64_t jitter_sum = 0;
    int overruns = 0; /* cycles exceeding 2x period */

    for (int i = 0; i < ticks; i++) {
        usleep((useconds_t)period_us);

        int64_t cur = now_us();
        int64_t dt = cur - prev;
        int64_t jitter = (dt > period_us) ? (dt - period_us) : (period_us - dt);

        if (jitter > max_jitter) {
            max_jitter = jitter;
        }
        if (dt > period_us * 2) {
            overruns++;
        }
        jitter_sum += jitter;
        prev = cur;
    }

    int64_t total_us = now_us() - start;
    int64_t expected_us = (int64_t)ticks * period_us;
    double drift_ms = (double)(total_us - expected_us) / 1000.0;
    double avg_jitter_us = (double)jitter_sum / (double)ticks;

    printf("=== [Before] Naive usleep(1000) (%d ticks @ 1kHz) ===\n", ticks);
    printf("  Expected total : %.2f ms\n", (double)expected_us / 1000.0);
    printf("  Actual total   : %.2f ms (drift: %+.2f ms)\n",
           (double)total_us / 1000.0, drift_ms);
    printf("  Avg jitter     : %.1f us\n", avg_jitter_us);
    printf("  Max jitter     : %lld us\n", (long long)max_jitter);
    printf("  Overruns (>2ms): %d\n", overruns);
}

/* TODO (Day 2):
 * Implement run_absolute_loop() using CLOCK_MONOTONIC target timestamps
 * (next_tick += period_us) so cumulative timing drift stays near 0 ms.
 */

int main(void) {
    const int TICKS = 1000;          /* 1.0 second at 1 kHz */
    const int64_t PERIOD_US = 1000;  /* 1000 us = 1 ms */

    run_naive_usleep(TICKS, PERIOD_US);
    return 0;
}
