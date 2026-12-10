#include "motor.h"

#include <math.h>

static double clamp(double x, double lo, double hi) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}

void motor_init(Motor *m) {
    m->pos = 0.0;
    m->vel = 0.0;
    m->inertia = 0.02;          /* 0.02 kg*m^2 */
    m->viscous_friction = 0.05; /* Damping proportional to speed */
    m->coulomb_friction = 0.08; /* Constant dry friction opposing motion */
    m->max_torque = 5.0;        /* Torque limit: +/- 5.0 N*m */
}

void motor_step(Motor *m, double torque_cmd, double dt) {
    double torque = clamp(torque_cmd, -m->max_torque, m->max_torque);

    /* Friction opposes motion. If nearly stopped, static friction holds motor still. */
    double friction = m->viscous_friction * m->vel;
    if (fabs(m->vel) > 1e-4) {
        friction += (m->vel > 0.0) ? m->coulomb_friction : -m->coulomb_friction;
    } else if (fabs(torque) <= m->coulomb_friction) {
        m->vel = 0.0;
        return;
    } else {
        friction += (torque > 0.0) ? m->coulomb_friction : -m->coulomb_friction;
    }

    /* Newton's 2nd law for rotation: acc = (torque - friction) / J */
    double acc = (torque - friction) / m->inertia;
    m->vel += acc * dt;
    m->pos += m->vel * dt;
}
