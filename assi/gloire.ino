#include <Stepper.h>

// Motor characteristics
const int FULL_STEPS = 4096;  // steps per 360° rotation for 28BYJ-48

// Pin mapping for ULN2003 driver
const int MOTOR_A = 8;
const int MOTOR_B = 9;
const int MOTOR_C = 10;
const int MOTOR_D = 11;

// Stepper setup
Stepper driveMotor(FULL_STEPS, MOTOR_A, MOTOR_C, MOTOR_B, MOTOR_D);

// Convert degrees → steps
int degreesToSteps(int deg) {
  return (int)(deg * (FULL_STEPS / 360.0));
}

// Rotate motor by angle and direction
void rotateMotor(int angle, String direction) {
  int steps = degreesToSteps(angle);
  
  Serial.print("Requested: ");
  Serial.print(angle);
  Serial.print("° | Converted: ");
  Serial.print(steps);
  Serial.println(" steps");

  if (direction == "left") {
    driveMotor.step(-steps);
    Serial.println("➡ Turning counter-clockwise...");
  } 
  else if (direction == "right") {
    driveMotor.step(steps);
    Serial.println("➡ Turning clockwise...");
  } 
  else {
    Serial.println("⚠ Unknown direction! Use 'left' or 'right'.");
  }
}

void setup() {
  Serial.begin(9600);
  driveMotor.setSpeed(12);  // RPM speed
  Serial.println("Motor ready. Example: rotate 180 left");
}

void loop() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.startsWith("rotate")) {
      int space1 = input.indexOf(' ');
      int space2 = input.lastIndexOf(' ');

      int angle = input.substring(space1 + 1, space2).toInt();
      String direction = input.substring(space2 + 1);

      rotateMotor(angle, direction);
    } else {
      Serial.println("Invalid input. Format: rotate <angle> <left/right>");
    }
  }
}
