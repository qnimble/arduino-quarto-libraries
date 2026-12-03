/*
  Analog filter with adjustable gain, subtraction and cut-off frequency.

  Same as the AnalogFilter example, but b, c and the filter frequency can be
  changed at runtime from qControl or the serial port. The filter coefficient
  (Alpha) is recalculated automatically whenever the filter frequency changes.

  More details at https://qnimble.com/Quarto/Tutorials/AnalogFilter#adjustable-settings
*/

#include "qCommand.h"
qCommand qC;

double adc1;          // latest ADC1 value
double analogOutput;  // filtered output
double a;             // filter coefficient (alpha), set by calcAlpha
double b = 1.15;      // scaling on the second channel
double c = 3.75;      // scaling on subtracted signal
SmartData<double> filterFreq = 10; // filter cut-off frequency in kHz

void setup() {
  configureADC(1, 2, 0, BIPOLAR_5V, getADC1); // have ADC1 take measurement every 2 µs, ±5 V range
  configureADC(2, 2, 1, BIPOLAR_5V, getADC2); // have ADC2 take measurement every 2 µs, ±5 V range

  filterFreq.setLimits(0, 125); // restrict filter to between 0 and 125 kHz
  filterFreq.runOnUpdate(calcAlpha);
  calcAlpha(); // set alpha at start

  qC.assignVariable("b", &b);
  qC.assignVariable("c", &c);
  qC.assignVariable("Filter Frequency", &filterFreq);
  qC.assignVariable("Alpha", &a, true); // read only
}

void loop() {
  qC.readBinary();       // qControl
  qC.readSerial(Serial); // serial commands
  qC.readSerial(Serial2);
}

void calcAlpha(void) {
  double y = tan(PI * 2e-6 * filterFreq * 1e3); // 1e3 converts filterFreq from kHz to Hz
  a = 2 * y / (y + 1);
}

void getADC1() {
  adc1 = readADC1_from_ISR(); // store ADC1 voltage measurement
}

void getADC2() {
  double adc2 = readADC2_from_ISR(); // store ADC2 voltage measurement
  double preFilter = (adc1 - adc2 * b) * c;
  analogOutput = a * preFilter + (1 - a) * analogOutput;
  writeDAC(1, preFilter);    // write unfiltered value to DAC1
  writeDAC(2, analogOutput); // write filtered value to DAC2
}
