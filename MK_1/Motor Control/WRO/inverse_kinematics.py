import math

class ArmAngles:
    def __init__(self, coxa, femur, tibia, tarsus):
        self.coxa = coxa
        self.femur = femur
        self.tibia = tibia
        self.tarsus = tarsus

class InverseKinematics:
    def __init__(self, j1_height, j2_length, j3_length, j4_length):
        self.a1 = j1_height  # Coxa-Femur Z offset
        self.a2 = j2_length  # Femur length
        self.a3 = j3_length  # Tibia length
        self.a4 = j4_length  # Wrist to tool offset

    def clamp(self, val, min_val, max_val):
        return max(min_val, min(val, max_val))

    def compute(self, x, y, z, wrist_deg):
        Q1 = math.atan2(y, x)
        r1 = math.hypot(x, y)
        r2 = z - self.a1
        r3 = math.hypot(r1, r2)

        try:
            phi2 = (math.pi / 2) - math.atan2(r2, r1)
            phi1 = math.acos((-self.a3**2 + self.a2**2 + r3**2) / (2 * self.a2 * r3))
            Q2 = phi2 - phi1

            phi3 = math.acos((-r3**2 + self.a2**2 + self.a3**2) / (2 * self.a2 * self.a3))
            Q3 = math.pi - phi3
        except ValueError:
            return ArmAngles(90, 0, 90, wrist_deg)

        R2D = 180.0 / math.pi

        return ArmAngles(
            self.clamp(Q1 * R2D, 0.0, 180.0),
            self.clamp(Q2 * R2D, -90.0, 90.0),
            self.clamp(Q3 * R2D, 0.0, 180.0),
            self.clamp(wrist_deg, 0.0, 180.0)
        )

    def compute_wrist(self, point, prev_wrist_angle, new_wrist_angle):
        delta_theta = new_wrist_angle - prev_wrist_angle
        delta_theta_rad = math.radians(delta_theta)

        delta_x = self.a4 * (1 - math.cos(delta_theta_rad))
        delta_z = self.a4 * math.sin(delta_theta_rad)

        return [
            point[0] + delta_x,
            point[1],
            point[2] + delta_z
        ]
