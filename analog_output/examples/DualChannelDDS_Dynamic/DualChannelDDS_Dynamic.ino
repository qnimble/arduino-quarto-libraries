/*
  Two-channel DDS with adjustable frequency, phase and amplitude.

  An IntervalTimer updates the outputs every 5 µs:

    Analog Output 1  absolute value of a sine wave
    Analog Output 2  square of a phase-shifted sine wave
    Trigger 1        high for the second half of each period

  Adjust Freq (Hz), Phase (degrees) and Amp (volts) from qControl or the serial
  port, such as 'Freq 5e3'. Type 'help' for a list of commands. The green LED
  blinks to show the sketch is running.
*/

#include "qCommand.h"
#include "protothreads.h"
qCommand qC;
IntervalTimer updateTimer;

const uint8_t updateTime = 5; // DAC update period in µs

double frequency = 10e3;         // 10 kHz
double amplitude = 3;            // volts
SmartData<double> phaseShift = 90; // degrees
double phaseShiftRad;            // phaseShift in radians, set by calcPhase

void setup() {
  triggerMode(1, OUTPUT);                       // set Trigger 1 as output
  phaseShift.runOnUpdate(calcPhase);            // convert to radians only when phase changes
  calcPhase();
  updateTimer.begin(ddsUpdate, updateTime);     // update every 5 µs

  qC.setDefaultHandler(unknownCommand);
  qC.addCommand("Help", help);
  qC.assignVariable("Freq", &frequency);
  qC.assignVariable("Phase", &phaseShift);
  qC.assignVariable("Amp", &amplitude);
}

void calcPhase(void) {
  phaseShiftRad = phaseShift * PI / 180.0;
}

void ddsUpdate() {
  static double phase = 0;
  phase += 2 * PI * frequency * updateTime * 1e-6; // increment phase by 2*pi*frequency*updateTime
  triggerWrite(1, phase > PI); // trigger high for 180° to 360°, low for 0° to 180°

  writeDAC(1, fabs(amplitude * sin(phase)));             // absolute value of sine wave
  writeDAC(2, amplitude * sq(sin(phase + phaseShiftRad))); // square of phase-shifted sine wave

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

void loop(void) {
  qC.readBinary();       // qControl
  qC.readSerial(Serial); // serial commands
  qC.readSerial(Serial2);
  blinkLED();
}

void help(qCommand& qC, Stream& S) {
  S.println("Available commands are:");
  qC.printAvailableCommands(S);
}

void unknownCommand(const char* command, qCommand& qC, Stream& S) {
  S.printf("Unknown command ('%s'). Type 'help' for a list of commands\n", command);
}
