/*
  Independent PID servos on 4 channels.

  Each Analog Input drives the matching Analog Output with its own PID loop and
  setpoint. The green LED blinks to show the sketch is running.

  See https://qnimble.com/Quarto/Tutorials/BasicServo for how the PID loop works.
*/

#include "protothreads.h"

const double setpoint1 = 0.25; // target value for ADC1 to read
const double setpoint2 = 1.50; // target value for ADC2 to read
const double setpoint3 = -1.75; // target value for ADC3 to read
const double setpoint4 = 4.25; // target value for ADC4 to read

void setup(void) {
  configureADC(1, 4, 0, BIPOLAR_1250mV, getADC1); // measure every 4 µs, ±1.25 V range
  configureADC(2, 4, 1, BIPOLAR_2500mV, getADC2); // measure every 4 µs, ±2.5 V range
  configureADC(3, 4, 2, BIPOLAR_5V, getADC3); // measure every 4 µs, ±5 V range
  configureADC(4, 4, 3, BIPOLAR_10V, getADC4); // measure every 4 µs, ±10 V range
}

void getADC1(void) {
  static double integral = 0;
  static double prevADC = 0;
  double newADC = readADC1_from_ISR(); // read ADC voltage

  double prop = (newADC - setpoint1) * 1.975; // proportional
  integral += (newADC - setpoint1) * 0.01;    // integral
  double diff = (newADC - prevADC) * 0.00001;  // differential
  double newDAC = prop + integral + diff;

  writeDAC(1, -newDAC); // invert for negative feedback
  prevADC = newADC;
}

void getADC2(void) {
  static double integral = 0;
  static double prevADC = 0;
  double newADC = readADC2_from_ISR(); // read ADC voltage

  double prop = (newADC - setpoint2) * 1.975; // proportional
  integral += (newADC - setpoint2) * 0.01;    // integral
  double diff = (newADC - prevADC) * 0.00001;  // differential
  double newDAC = prop + integral + diff;

  writeDAC(2, -newDAC); // invert for negative feedback
  prevADC = newADC;
}

void getADC3(void) {
  static double integral = 0;
  static double prevADC = 0;
  double newADC = readADC3_from_ISR(); // read ADC voltage

  double prop = (newADC - setpoint3) * 1.975; // proportional
  integral += (newADC - setpoint3) * 0.01;    // integral
  double diff = (newADC - prevADC) * 0.00001;  // differential
  double newDAC = prop + integral + diff;

  writeDAC(3, -newDAC); // invert for negative feedback
  prevADC = newADC;
}

void getADC4(void) {
  static double integral = 0;
  static double prevADC = 0;
  double newADC = readADC4_from_ISR(); // read ADC voltage

  double prop = (newADC - setpoint4) * 1.975; // proportional
  integral += (newADC - setpoint4) * 0.01;    // integral
  double diff = (newADC - prevADC) * 0.00001;  // differential
  double newDAC = prop + integral + diff;

  writeDAC(4, -newDAC); // invert for negative feedback
  prevADC = newADC;
}

ptFunc blinkLED(void) {
  PT_FUNC_START(pt);
  while (true) {
    toggleLEDGreen();
    PT_SLEEP(pt, 500);
  }
  PT_FUNC_END(pt);
}

void loop(void) {
  blinkLED();
}
