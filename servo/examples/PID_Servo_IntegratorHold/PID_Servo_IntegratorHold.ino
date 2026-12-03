/*
  Basic PID servo with integrator hold.

  Same as PID_Servo_1CH, but Trigger 1 controls the servo: while Trigger 1 is
  high the servo runs, and while it is low the output holds its last value. An
  interrupt on both edges of Trigger 1 updates servoActive.

  More details at https://qnimble.com/Quarto/Tutorials/BasicServo#feature-integrator-hold
*/

const double setpoint = 0.25; // target value for the ADC to read
bool servoActive;

void setup(void) {
  triggerMode(1, INPUT);                               // set Trigger 1 as input
  servoActive = triggerRead(1);                        // set servoActive based on the initial Trigger 1 level
  enableInterruptTrigger(1, BOTH_EDGES, &servoEnable); // run servoEnable on any change to Trigger 1
  configureADC(1, 1, 0, BIPOLAR_1250mV, getADC1);      // have ADC take measurement every 1 µs, ±1.25 V range
}

void servoEnable(void) {
  servoActive = triggerRead(1);
}

void getADC1(void) {
  static double integral = 0;
  static double prevADC = 0;
  double newADC = readADC1_from_ISR(); // read ADC voltage

  if (servoActive) {
    double prop = (newADC - setpoint) * 1.975; // proportional
    integral += (newADC - setpoint) * 0.01;    // integral
    double diff = (newADC - prevADC) * 0.00001; // differential, turned down for accurate bandwidth measurement
    double newDAC = prop + integral + diff;
    writeDAC(1, -newDAC); // invert for negative feedback
  }
  prevADC = newADC; // store new ADC value for differential calculation
}
