#include "motor.h"

#include <stdio.h>

int main(void) {
    Motor m;
    motor_init(&m);

    const double dt = 0.001; /* 1 ms (1 kHz) */
    const int total_ms = 1000;

    printf("Open-loop virtual motor test (0~500ms: +1.0 N*m, 500~1000ms: 0.0 N*m)\n");
    printf("%6s | %10s | %10s | %10s\n", "t(ms)", "torque", "vel(rad/s)", "pos(rad)");
    printf("-------+------------+------------+-----------\n");

    for (int step = 0; step <= total_ms; step++) {
        double torque = (step < 500) ? 1.0 : 0.0;

        if (step % 100 == 0) {
            printf("%6d | %10.2f | %10.3f | %10.3f\n",
                   step, torque, m.vel, m.pos);
        }
        motor_step(&m, torque, dt);
    }

    return 0;
}
