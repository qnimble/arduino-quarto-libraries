/*
  Two-channel direct digital synthesis (DDS).

  An IntervalTimer updates the outputs every 5 µs:

    Analog Output 1  absolute value of a 200 Hz sine wave
    Analog Output 2  absolute value of a 200 Hz cosine wave
    Trigger 1        high for the second half of each period

  The green LED blinks to show the sketch is running.
*/

#include "protothreads.h"

IntervalTimer updateTimer;

void setup() {
  triggerMode(1, OUTPUT);           // set Trigger 1 as output
  updateTimer.begin(ddsUpdate, 5);  // update every 5 µs
}

void ddsUpdate() {
  static double phase = 0;
  phase += 2 * PI / 1000;           // increment phase by 1/1000 of a period (0.36°)
  triggerWrite(1, phase > PI);      // trigger high for 180° to 360°, low for 0° to 180°

  writeDAC(1, fabs(3.4 * sin(phase))); // absolute value of 200 Hz sine wave
  writeDAC(2, fabs(3.4 * cos(phase))); // absolute value of 200 Hz cosine wave

  if (phase >= 2 * PI) { // keep phase between 0 and 2*PI
    phase -= 2 * PI;
  }
}

ptFunc blinkLED(void) {
  PT_FUNC_START(pt);
  while (true) {
    toggleLEDGreen();
    PT_SLEEP(pt, 500);
  }
  PT_FUNC_END(pt);
}

void loop() {
  blinkLED();
}
