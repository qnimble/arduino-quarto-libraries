/*
  Full-featured PID servo, adjustable from qControl or the serial port.

  Reads Analog Input 1 every 1 µs (±1.25 V range), runs a PID loop and writes
  the result to Analog Output 1. These variables can be changed at runtime:

    Servo        turn the servo on (1) or off (0); off zeroes the output and integrator
    Setpoint     target value for the ADC, in volts
    PGain        proportional gain
    IntFreq      frequency (Hz) where the integrator crosses unity gain (0 is off)
    DiffFreq     frequency (Hz) where the differential crosses unity gain (0 is off)
    DiffMaxFreq  frequency (Hz) above which the differential gain stops rising

  While Trigger 1 is high, the servo output holds its value (integrator hold).
  The green LED blinks to show the sketch is running.

  Use qControl (https://qcontrol.qnimble.com) or type commands into the serial
  port, such as 'PGain 1.5' or 'IntFreq 1e3'. Type 'help' for a list of commands.

  See https://qnimble.com/Quarto/Tutorials/BasicServo for how the PID loop works.
*/

#include "qCommand.h"
qCommand qC;
IntervalTimer blink; // blink the LED from a timer interrupt

/* Fixed constants */
const uint8_t sampleTime = 1;                    // sample every 1 µs
const double toHz = 2 * PI * sampleTime * 1e-6;  // converts a frequency in Hz to a per-sample gain

/* Adjustable settings */
SmartData<bool> servoActive = false;
SmartData<double> setpoint = 0.0;
SmartData<double> propGain = 1.975;
SmartData<double> intFreq = 0;
SmartData<double> diffFreq = 0;
SmartData<double> diffFreqMax = 250e3 / sampleTime;

/* Values derived from the settings, recalculated only when a setting changes */
double intGain = 0;    // integrator gain per sample
double diffGain = 0;   // differential gain per sample
double diffAlpha = 1;  // IIR filter coefficient that limits the differential gain

volatile bool intHold; // true while Trigger 1 is high

void setup(void) {
  configureADC(1, sampleTime, 0, BIPOLAR_1250mV, getADC1); // measure every sampleTime µs, ±1.25 V range
  triggerMode(1, INPUT);                                   // set Trigger 1 as input
  intHold = triggerRead(1);                                // set integrator hold from the initial Trigger 1 level
  enableInterruptTrigger(1, BOTH_EDGES, &updateIntHold);   // update intHold on any change to Trigger 1
  blink.begin(toggleLEDGreen, 500e3);                      // toggle the green LED every 500,000 µs

  // A differential filter above a quarter of the sample rate has no effect
  diffFreqMax.setLimits(0, 250e3 / sampleTime);
  intFreq.runOnUpdate(calcGains);
  diffFreq.runOnUpdate(calcGains);
  diffFreqMax.runOnUpdate(calcGains);
  calcGains(); // set derived values at start

  qC.setDefaultHandler(unknownCommand);
  qC.addCommand("Help", help);
  qC.assignVariable("Servo", &servoActive);
  qC.assignVariable("Setpoint", &setpoint);
  qC.assignVariable("PGain", &propGain);
  qC.assignVariable("IntFreq", &intFreq);
  qC.assignVariable("DiffFreq", &diffFreq);
  qC.assignVariable("DiffMaxFreq", &diffFreqMax);
}

void loop(void) {
  qC.readBinary();       // qControl
  qC.readSerial(Serial); // serial commands
  qC.readSerial(Serial2);
}

void calcGains(void) {
  intGain = intFreq * toHz;
  diffGain = (diffFreq > 0) ? 1 / (diffFreq * toHz) : 0;
  double y = tan(PI * diffFreqMax * sampleTime * 1e-6);
  diffAlpha = 2 * y / (y + 1); // see the Analog Filter tutorial for this IIR filter
}

void updateIntHold(void) {
  intHold = triggerRead(1);
}

void getADC1(void) {
  static double integral = 0;
  static double prevADC = 0;
  static double diffFiltered = 0;
  double newADC = readADC1_from_ISR(); // read ADC voltage

  if (!servoActive) {
    writeDAC(1, 0.0); // output zero while the servo is off
    integral = 0;     // and reset the integrator
    diffFiltered = 0;
  } else if (!intHold) { // skip updates (hold the output) while Trigger 1 is high
    double error = newADC - setpoint;
    integral += error * intGain;
    diffFiltered = diffAlpha * (newADC - prevADC) + (1 - diffAlpha) * diffFiltered;
    double newDAC = error * propGain + integral + diffFiltered * diffGain;
    writeDAC(1, -newDAC); // invert for negative feedback
  }
  prevADC = newADC; // store new ADC value for differential calculation
}

void help(qCommand& qC, Stream& S) {
  S.println("Available commands are:");
  qC.printAvailableCommands(S);
}

void unknownCommand(const char* command, qCommand& qC, Stream& S) {
  S.printf("Unknown command ('%s'). Type 'help' for a list of commands\n", command);
}
