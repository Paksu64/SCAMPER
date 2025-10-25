#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>
#include <math.h>
#include "InverseKinematics.h"

Adafruit_PWMServoDriver pwmDriver = Adafruit_PWMServoDriver();
InverseKinematics ikSolver(0.0, 93.25, 145.6, 51.3);

/* ---------- Cartesian way-points ------------------------------------------------ */
GaitStep targetGait[] = { {100,0,20},{125,0,20},{180,0,20}, {200,0,20}};
const int GAIT_COUNT = sizeof(targetGait)/sizeof(GaitStep);

/* ---------- run-time state ------------------------------------------------------ */
GaitStep  prevStep      = {0,0,239};

int       gaitIndex     = 0;
bool      gaitFinished  = false;

double    wristHome     = 90.0;      // start wrist angle
double    wristNow      = 90.0;
const double wristMax   = 130.0;     // end of twist
const double wristStep  = 0.5;       // deg per frame

float     alpha         = 0.6;       // LPF factor
float     tol           = 3.0;       // mm tolerance

/* ---------- joystick -> ADC pins ---------- */
const int JOY_X_PIN = 34;        // VRx
const int JOY_Y_PIN = 35;        // VRy
const int DEADZONE  = 120;       // raw ADC counts (12-bit) to ignore around centre

/* ---------- workspace mapping ------------- */
const int OUT_MIN =   0;         // servo angle or arbitrary units
const int OUT_MAX = 180;

/* ---------- servo config ------------------------------------------------------- */
#define COXA_CH   0
#define FEMUR_CH  1
#define TIBIA_CH  2
#define TARSUS_CH 3
#define SERVO_MIN 100
#define SERVO_MAX 520

/* ------------------------------------------------------------------------------- */
void setup()
{
  Serial.begin(115200);
  pwmDriver.begin();
  pwmDriver.setPWMFreq(50);
  delay(10);
  Serial.println("IK demo ready");
}

/* ------------------------------------------------------------------------------- */
void loop()
{
  ınt po
  /* ---------------- phase 1 : gait -------------------------------------------- */
  // if (!gaitFinished)
  // {
  //   GaitStep smooth = low_pass(targetGait[gaitIndex], prevStep, alpha);
  //   prevStep = smooth;

  //   ArmAngles a = ikSolver.compute(smooth.x, smooth.y, smooth.z, wristHome);
  //   moveArm(a);
  //   printPose(smooth, a);

  //   if (closeTo(smooth, targetGait[gaitIndex]))
  //   {
  //     gaitIndex++;
  //     if (gaitIndex >= GAIT_COUNT)  { gaitFinished = true; }
  //   }
  //   delay(100);
  //   return;
  // }

  /* ---------------- phase 2 : wrist twist ------------------------------------- */
  // if (wristNow <= wristMax)
  // {
  //   GaitStep corrected = ikSolver.computeWrist(prevStep.x, prevStep.y, prevStep.z, wristHome, wristNow);
  //   ArmAngles a = ikSolver.compute(corrected.x, corrected.y, corrected.z, wristNow);
  //   moveArm(a);
  //   printPose(corrected, a);

  //   prevStep  = corrected;
  //   wristNow += wristStep;
  //   delay(20);
  //   return;
  // }

  /* ---------------- reset ----------------------------- */
  gaitIndex     = 0;
  gaitFinished  = false;
  wristNow      = wristHome; // back to 90 degrees
  delay(1000);
}

/* --------------------------------- helpers --------------------------------- */
void printPose(const GaitStep& p, const ArmAngles& a)
{
  Serial.printf("XYZ(%.1f, %.1f, %.1f)  →  Ang(%.1f, %.1f, %.1f, %.1f)\n",
                p.x, p.y, p.z,
                a.coxa, a.femur, a.tibia, a.tarsus);
}

bool closeTo(const GaitStep& a, const GaitStep& b)
{
  return (fabs(a.x-b.x) < tol &&
          fabs(a.y-b.y) < tol &&
          fabs(a.z-b.z) < tol);
}

void moveArm(const ArmAngles& ang)
{
  moveServo(COXA_CH  , ang.coxa);
  moveServo(FEMUR_CH , map(ang.femur,-90,90,180,0));
  moveServo(TIBIA_CH , map(ang.tibia,0,180,180,0));
  moveServo(TARSUS_CH, ang.tarsus);
}

void moveServo(uint8_t ch, float deg)
{
  deg = constrain(deg,0,180);
  int pulse = map(deg,0,180,SERVO_MIN,SERVO_MAX);
  pwmDriver.setPWM(ch,0,pulse);
}

GaitStep low_pass(GaitStep target, GaitStep prev, float alpha)
{
    GaitStep result;
    result.x = alpha * prev.x + (1 - alpha) * target.x;
    result.y = alpha * prev.y + (1 - alpha) * target.y;
    result.z = alpha * prev.z + (1 - alpha) * target.z;
    return result;
}
