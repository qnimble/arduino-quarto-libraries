/*
  Pulsed arbitrary output waveform.

  Every time Trigger 1 goes high, Analog Output 1 plays 10 periods of a 10 kHz
  sine wave. An IntervalTimer sets how often the DAC updates.

  More details at https://qnimble.com/Quarto/Examples/Pulsed_Output
*/

IntervalTimer dacTimer;          // sets the update rate for the DAC
const uint8_t updateTime = 1;     // DAC update period in µs
const double frequency = 10e3;    // 10 kHz sine wave
const uint32_t numberOfPeriods = 10;
const uint32_t totalUpdates = numberOfPeriods / (frequency * updateTime * 1e-6) + 0.5; // DAC updates in the pattern
volatile uint32_t dacCounts = 0;  // how many DAC updates have been completed

void setup() {
  triggerMode(1, INPUT);                                   // set Trigger 1 as input
  enableInterruptTrigger(1, RISING_EDGE, &startPattern);   // on rising edge, run startPattern
}

void startPattern() {
  dacCounts = 0; // restart the pattern
  dacTimer.begin(updateDAC, updateTime); // call updateDAC every updateTime µs
}

void updateDAC() {
  double value = 2.5 * sin(dacCounts * 2 * PI * frequency * updateTime * 1e-6); // generate sine wave
  writeDAC(1, value);
  dacCounts++;
  if (dacCounts >= totalUpdates) { // stop after numberOfPeriods
    dacTimer.end();
  }
}
