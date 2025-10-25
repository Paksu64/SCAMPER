#include "InverseKinematics.h"

InverseKinematics::InverseKinematics(double coxa_femur_height, double femur_tibia_length, double tibia_tarsus_length, double tibia_TT_length)
    : a1(coxa_femur_height), a2(femur_tibia_length), a3(tibia_tarsus_length), a4(tibia_TT_length) {}

double InverseKinematics::clamp(double val, double minVal, double maxVal) {
    if (val < minVal) return minVal;
    if (val > maxVal) return maxVal;
    return val;
}

ArmAngles InverseKinematics::compute(double x, double y, double z, double wristDeg) {
    ArmAngles ang;

    double Q1   = atan2(y, x);
    double r1   = hypot(x, y);
    double r2   = z - a1;                               // (+) = above hip if +Z up
    double r3   = hypot(r1, r2);

    double phi2 = (M_PI / 2) - atan2(r2, r1); // M_PI / 2 = 90 degrees
    double phi1 = acos( ( -pow(a3, 2) +pow(a2, 2) +pow(r3, 2)) /
                              (2.0 * a2 * r3));

    double Q2   = phi2 - phi1;

    double phi3 = acos( ( -pow(r3, 2) +pow(a2, 2) +pow(a3, 2)) /
                              (2.0 * a2  *a3));
    double Q3   = M_PI - phi3;

    const double R2D = 180.0 / M_PI;

    ang.coxa  = clamp(Q1 * R2D,   0.0, 180.0);            // yaw 0-180
    ang.femur = clamp(Q2 * R2D, -90.0,  90.0);            // pitch ±90
    ang.tibia = clamp(Q3 * R2D,   0.0, 180.0);            // knee  0-180
    ang.tarsus= clamp(wristDeg, 0.0, 180.0);            // wrist 0-180

    return ang;
}

GaitStep InverseKinematics::computeWrist(double x_current, double y_current, double z_current, double prev_wrist_angle, double new_wrist_angle) {
    GaitStep updated_position;

    double delta_theta = new_wrist_angle - prev_wrist_angle; 
    double delta_theta_rad = delta_theta * (M_PI / 180.0);

    double deltaX = a4 * (1 - cos(delta_theta_rad));
    double deltaZ = a4 * sin(delta_theta_rad);

    double x_target = x_current + deltaX;
    double z_target = z_current + deltaZ;

    updated_position.x = x_target;
    updated_position.y = y_current;
    updated_position.z = z_target;

    return updated_position;
}
