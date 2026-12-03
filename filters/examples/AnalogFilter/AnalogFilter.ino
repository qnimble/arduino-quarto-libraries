/*
  Analog filter with gain and subtraction.

  Samples Analog Inputs 1 and 2 at 500 kHz each (±5 V range) and calculates
  (V1 - b * V2) * c. The unfiltered result goes to Analog Output 1 and a 10 kHz
  low-pass filtered copy goes to Analog Output 2.

  More details at https://qnimble.com/Quarto/Tutorials/AnalogFilter
*/

double adc1;            // latest ADC1 value
double analogOutput;    // filtered output
double a = 0.11838;     // filter coefficient (alpha) for a 10 kHz filter
double b = 1.15;        // scaling on the second channel
double c = 3.75;        // scaling on subtracted signal

void setup() {
  configureADC(1, 2, 0, BIPOLAR_5V, getADC1); // have ADC1 take measurement every 2 µs, ±5 V range
  configureADC(2, 2, 1, BIPOLAR_5V, getADC2); // have ADC2 take measurement every 2 µs, ±5 V range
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
