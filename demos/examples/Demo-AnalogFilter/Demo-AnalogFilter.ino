/*
  Two low-pass filters on one input.

  Samples Analog Input 1 every 2 µs (±10 V range) and writes two low-pass
  filtered copies of it: filter A to Analog Output 1 and filter B to Analog
  Output 2. Set the cut-off frequencies (in Hz) with FilterA and FilterB from
  qControl or the serial port, such as 'FilterA 500'. Type 'help' for a list of
  commands. The green LED blinks to show the sketch is running.

  More details at https://qnimble.com/Quarto/Tutorials/AnalogFilter
*/

#include "qCommand.h"
#include "protothreads.h"
qCommand qC;

const uint8_t sampleTime = 2; // ADC sample period in µs

SmartData<double> filterA = 1e3;  // filter A cut-off frequency in Hz
SmartData<double> filterB = 10e3; // filter B cut-off frequency in Hz
double alphaA;                    // IIR coefficient for filter A, set by calcAlphas
double alphaB;                    // IIR coefficient for filter B, set by calcAlphas

void setup(void) {
  configureADC(1, sampleTime, 0, BIPOLAR_10V, getADC1); // have ADC take measurement every 2 µs, ±10 V range

  filterA.setLimits(0, 250e3 / sampleTime); // filters must be below a quarter of the sample rate
  filterB.setLimits(0, 250e3 / sampleTime);
  filterA.runOnUpdate(calcAlphas);
  filterB.runOnUpdate(calcAlphas);
  calcAlphas(); // set alphas at start

  qC.setDefaultHandler(unknownCommand);
  qC.addCommand("Help", help);
  qC.assignVariable("FilterA", &filterA);
  qC.assignVariable("FilterB", &filterB);
}

void loop(void) {
  qC.readBinary();       // qControl
  qC.readSerial(Serial); // serial commands
  qC.readSerial(Serial2);
  blinkLED();
}

ptFunc blinkLED(void) {
  PT_FUNC_START(pt);
  while (true) {
    toggleLEDGreen();
    PT_SLEEP(pt, 500);
  }
  PT_FUNC_END(pt);
}

double calcAlpha(double cutoffHz) {
  double y = tan(PI * cutoffHz * sampleTime * 1e-6);
  return 2 * y / (y + 1);
}

void calcAlphas(void) {
  alphaA = calcAlpha(filterA);
  alphaB = calcAlpha(filterB);
}

void getADC1(void) {
  static double outputA = 0;
  static double outputB = 0;
  double newADC = readADC1_from_ISR(); // read ADC voltage

  outputA = alphaA * newADC + (1 - alphaA) * outputA; // IIR low-pass filter A
  outputB = alphaB * newADC + (1 - alphaB) * outputB; // IIR low-pass filter B
  writeDAC(1, outputA);
  writeDAC(2, outputB);
}

void help(qCommand& qC, Stream& S) {
  S.println("Available commands are:");
  qC.printAvailableCommands(S);
}

void unknownCommand(const char* command, qCommand& qC, Stream& S) {
  S.printf("Unknown command ('%s'). Type 'help' for a list of commands\n", command);
}
