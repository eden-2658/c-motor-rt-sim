#ifndef MOTOR_H
#define MOTOR_H

/* 1-DOF virtual DC/servo motor model with inertia and friction. */
typedef struct {
    double pos;              /* Current angle [rad] */
    double vel;              /* Current angular velocity [rad/s] */
    double inertia;          /* Rotor + load inertia J [kg*m^2] */
    double viscous_friction; /* Viscous damping b [N*m*s/rad] */
    double coulomb_friction; /* Constant dry friction [N*m] */
    double max_torque;       /* Actuator torque saturation limit [N*m] */
} Motor;

void motor_init(Motor *m);
void motor_step(Motor *m, double torque_cmd, double dt);

#endif /* MOTOR_H */
