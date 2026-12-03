/*
  Two-channel output from precalculated waveforms.

  When a waveform is too slow to calculate in real time, calculate it once in
  setup() and then play it back. This sketch fills two 1,000,000-point arrays in
  external memory (EXTMEM, 32 MB; internal memory is 512 KB) and an
  IntervalTimer writes them to Analog Outputs 1 and 2 every 5 µs. The green LED
  blinks to show the sketch is running.
*/

#include "protothreads.h"

const uint32_t dataSize = 1000000;
EXTMEM int16_t ch1[dataSize]; // raw DAC values for Analog Output 1
EXTMEM int16_t ch2[dataSize]; // raw DAC values for Analog Output 2
IntervalTimer updateTimer;

void setup() {
  // precalculate the analog output values
  for (uint32_t i = 0; i < dataSize; i++) {
    ch1[i] = 18000 * sin(2 * PI * i / 100) + 11000 * cos(2 * PI * i / 4600 + 0.034) * sin(2 * PI * i / 200 + 0.134);
    ch2[i] = 12000 * cos(2 * PI * i / 124) + 17000 * cos(2 * PI * i / 1000 + 0.45) * sin(2 * PI * i / 430 + 0.64);
  }

  updateTimer.begin(ddsUpdate, 5); // update every 5 µs
}

void ddsUpdate() {
  static uint32_t count = 0;
  writeDACRAW(1, ch1[count]);
  writeDACRAW(2, ch2[count]);
  count++;
  if (count >= dataSize) { // start over at the end of the buffer
    count = 0;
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
