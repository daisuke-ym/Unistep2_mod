/*
 * Unistep2_mod example: zigzag
 *
 * 2025/08/03
 * Daisuke YAMASHITA
 */

#include <Unistep2_mod.h>

// Define some steppers and the pins they will use
Unistep2_mod stepperX(2, 3, 4, 5, 4096, 1000); // pins for IN1, IN2, IN3, IN4, steps per rev, step delay(in micros)
Unistep2_mod stepperY(6, 7, 8, 9, 4096, 1000);

unsigned long steps = 4000;

void setup() {
  stepperX.move(steps);
  stepperY.move(steps);
}

void loop() {
  static unsigned long currentMillis = millis();
  static boolean side = false;

  // We need to call run() frequently during loop()
  stepperX.run();
  stepperY.run();

  if (millis() - currentMillis >= 1000) {
    if (side) {
      stepperX.stepDelay(2000);
      stepperY.stepDelay(1000);
    }
    else {
      stepperX.stepDelay(1000);
      stepperY.stepDelay(2000);
    }
    side = !side; // Toggle side
    currentMillis = millis();
  }

  if ( stepperX.stepsToGo() == 0 && stepperY.stepsToGo() == 0){
    delay(500);
    steps = -1 * steps; // Reverse direction
    stepperX.move(steps);
    stepperY.move(steps);
  }
}
