#ifndef INVERSE_KINEMATICS_H
#define INVERSE_KINEMATICS_H

#include <math.h>

struct ArmAngles {
    double coxa;
    double femur;
    double tibia;
    double tarsus;
};

struct GaitStep {
  double x;
  double y;
  double z;
};

class InverseKinematics {
private:
    double a1;
    double a2;
    double a3;
    double a4;

    double clamp(double val, double minVal, double maxVal);

public:
    InverseKinematics(double j1_height, double j2_length, double j3_length, double j4_length);
    ArmAngles compute(double x_target, double y_target, double z_target, double wrist_angle);
    GaitStep computeWrist(double  x_current, double  y_current, double  z_current, double  prev_wrist_angle, double  new_wrist_angle);
};

#endif // INVERSE_KINEMATICS_H
