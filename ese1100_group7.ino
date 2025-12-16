#include <vehicle.h>
#include <ACB_CAR_ARM.h>

vehicle myCar;
ACB_CAR_ARM CAR_ARM;

void setup() {
  Serial.begin(115200);

  // Initialize car and arm
  myCar.Init();
  CAR_ARM.Chassis_angle_adjust(5);
  CAR_ARM.Slight_adjust(0,0);

  // IMPORTANT: ARM servo pins for QD007/QD001
  // (Shoulder, Elbow, Wrist, Claw, Chassis rotation)
  CAR_ARM.ARM_init(25, 26, 27, 33, 4);

  myCar.Move(Stop, 0);
  delay(500);
}

void loop() {

  // ⭐ 1. MOVE FORWARD
  myCar.Move(Forward, 255);
  delay(2000);   // forward time (change for distance)
  myCar.Move(Stop, 0);
  delay(1000);

  // ⭐ 2. ROTATE BASE TWICE
  CAR_ARM.ChassisCmd(160);   // turn right
  delay(1000);
  CAR_ARM.ChassisCmd(90);    // center
  delay(800);

  CAR_ARM.ChassisCmd(20);    // turn left
  delay(1000);
  CAR_ARM.ChassisCmd(90);    // center again
  delay(800);

  // ⭐ 3. LOWER ARM
  // These are safe angles from AceBot examples
  CAR_ARM.ShoulderCmd(120);    // lower shoulder
  delay(1200);
  CAR_ARM.WristCmd(90);        // stabilize wrist
  delay(800);

  // ⭐ 4. OPEN CLAWS TO GRAB
  CAR_ARM.ClawsCmd(150);    // open
  delay(1200);

  // ⭐ 5. CLOSE CLAWS TO PICK OBJECT
  CAR_ARM.ClawsCmd(90);     // close (AceBot recommended grip angle)
  delay(1500);

  // ⭐ 6. RAISE ARM BACK UP
  CAR_ARM.ShoulderCmd(180);    // raise
  delay(1500);

  // FINISH
  myCar.Move(Stop, 0);

  while (true);  // stop forever
}

