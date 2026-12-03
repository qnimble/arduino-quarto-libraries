/*
  Basic PID servo on one channel.

  Reads Analog Input 1 every 1 µs (±1.25 V range), runs a PID loop that drives
  the input toward the setpoint, and writes the result to Analog Output 1.
  Connect Analog Output 1 to Analog Input 1 to have the Quarto lock to itself.

  More details at https://qnimble.com/Quarto/Tutorials/BasicServo
*/

const double setpoint = 0.25; // target value for the ADC to read

void setup(void) {
  configureADC(1, 1, 0, BIPOLAR_1250mV, getADC1); // have ADC take measurement every 1 µs, ±1.25 V range
}

void getADC1(void) {
  static double integral = 0;
  static double prevADC = 0;
  double newADC = readADC1_from_ISR(); // read ADC voltage

  double prop = (newADC - setpoint) * 1.975; // proportional
  integral += (newADC - setpoint) * 0.01;    // integral
  double diff = (newADC - prevADC) * 0.00001; // differential, turned down for accurate bandwidth measurement
  double newDAC = prop + integral + diff;

  writeDAC(1, -newDAC); // invert for negative feedback
  prevADC = newADC;     // store new ADC value for differential calculation
}
