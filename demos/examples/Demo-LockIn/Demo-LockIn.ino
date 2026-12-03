/*
  Lock-in amplifier demo with every stage on its own output.

  The same lock-in as the Basic_LockIn example, but it also shows the
  intermediate signals:

    Analog Output 1  reference sine wave
    Analog Output 2  input multiplied by the reference (before filtering)
    Analog Output 3  filtered lock-in output

  Adjust Freq, Phase, Amp and Filter from qControl or the serial port. Type
  'help' for a list of commands. The blue LED blinks to show the sketch is running.

  More details at https://qnimble.com/Quarto/AppNotes/LockIn
*/

#include "qCommand.h"
#include "protothreads.h"
qCommand qC;

const uint8_t sampleTime = 2; // ADC sample period in µs

double frequency = 10e3;
double phase = 0;
double amplitude = 5;
SmartData<double> filterFreq = 1e3; // filter cut-off frequency in Hz
SmartData<double> output = 0;       // filtered output, shown live in qControl
double alpha;                       // IIR filter coefficient, set by calcAlpha

void setup(void) {
  configureADC(1, sampleTime, 0, BIPOLAR_10V, getADC1); // have ADC take measurement every 2 µs, ±10 V range

  filterFreq.setLimits(0, 250e3 / sampleTime); // filter must be below a quarter of the sample rate
  filterFreq.runOnUpdate(calcAlpha);           // recalculate alpha whenever the filter changes
  calcAlpha();                                 // set alpha at start

  qC.setDefaultHandler(unknownCommand);
  qC.addCommand("Help", help);
  qC.assignVariable("Freq", &frequency);
  qC.assignVariable("Phase", &phase);
  qC.assignVariable("Amp", &amplitude);
  qC.assignVariable("Filter", &filterFreq);
  qC.assignVariable("Output", &output, true); // read only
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
    toggleLEDBlue();
    PT_SLEEP(pt, 500);
  }
  PT_FUNC_END(pt);
}

void calcAlpha(void) {
  double y = tan(PI * filterFreq * sampleTime * 1e-6);
  alpha = 2 * y / (y + 1);
}

void getADC1(void) {
  static double nextSin = 0;
  static double nextSinWithPhase = 0;
  static double cycle = 0; // phase / (2*pi), so one cycle is 1
  double newADC = readADC1_from_ISR(); // read ADC voltage

  writeDAC(1, amplitude * nextSin);                // DAC output is sin(2*pi*cycle)
  double multiplied = newADC * nextSinWithPhase;   // demodulate
  output = alpha * multiplied + (1 - alpha) * output; // apply IIR filter on multiplied value
  writeDAC(2, multiplied);
  writeDAC(3, output);

  // precalculate the sine values for the next sample
  cycle += frequency * sampleTime * 1e-6; // advance by frequency / sample rate
  if (cycle > 1) cycle -= 1;              // wrap so cycle does not overflow
  nextSin = sin(2 * PI * cycle);
  nextSinWithPhase = sin(2 * PI * (cycle + phase / 360)); // phase in degrees
}

void help(qCommand& qC, Stream& S) {
  S.println("Available commands are:");
  qC.printAvailableCommands(S);
}

void unknownCommand(const char* command, qCommand& qC, Stream& S) {
  S.printf("Unknown command ('%s'). Type 'help' for a list of commands\n", command);
}
