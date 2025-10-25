void setup() {
  Serial.begin(115200);
  Serial.println("IK test ready");
  delay(20);
}

void loop() {
  IK(150, 0, 20);
  delay(1000);
  IK(150, 0, -20);
  delay(1000);
  IK(-150, 0, -20);
  delay(1000);
}

void IK(double x, double y, double z){
    double a1= 0;
    double a2=95;
    double a3=145;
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
}