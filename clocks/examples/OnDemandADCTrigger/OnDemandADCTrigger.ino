/*
  This example will sample the ADC 'on-demand' from the Quarto. We will configure
  the ADC clock to be external on Trigger 1, but drive the trigger 1 output to
  cause the ADC to sample the data. Trigger 1 can controlled with the triggerWrite
  command, but in this example we will instead use the trigger clock functions to
  have the trigger 1 output a clock signal at a fixed frequency and then turn this
  functionality on and off to toggle ADC sampling. By configuring the Quarto, via
  the configureADC command, to fire every 1us, it will sample the ADC on every
  trigger signal.

  The green LED is on while sampling is enabled.

  Please note that only Quarto's running firmware 1.32.X or higher support this functionality.
  If you are running earlier firmware and want to update, please contact qNimble at
  https://qnimble.com/Contact

*/

#include "protothreads.h"

bool supported = false;

void setup() {
  triggerMode(2, OUTPUT); // set Trigger 2 as output for when ADC measurement occurs

  if (getFirmwareMinorRev() < 32) {
    supported = false;
    Serial.printf("Firmware Revision: %i.%i.%i does not support using external clock\n", getFirmwareMajorRev(), getFirmwareMinorRev(), getFirmwarePatchRev());
    Serial.println("If you want to upgrade the Quarto's firmware to support this feature, please contact qNimble");
  } else {
    supported = true;
    useExtADCClock(true, 1); // use Trigger 1 as external ADC clock
  }

  configureADC(1, 1, 0, BIPOLAR_2500mV, getADC1); // have ADC take measurement every 1 µs (with a 1 MHz ADC clock)
  setTriggerClockFreq(1e6); // set trigger output clock to 1 MHz
}

// Turn sampling on and off every 500 ms by enabling and disabling the Trigger 1 clock
ptFunc toggleSampling(void) {
  PT_FUNC_START(pt);
  while (true) {
    if (supported) {
      setLED(false, true, false);       // green while sampling
      useTriggerClockOutput(1, true);  // enable trigger output clock on Trigger 1
    } else {
      setLED(true, false, false);      // red if firmware is too old
      Serial.printf("Firmware Revision: %i.%i.%i does not support using external clock\n", getFirmwareMajorRev(), getFirmwareMinorRev(), getFirmwarePatchRev());
    }
    PT_SLEEP(pt, 500);
    setLED(false, false, false);
    useTriggerClockOutput(1, false);   // disable trigger output clock on Trigger 1
    PT_SLEEP(pt, 500);
  }
  PT_FUNC_END(pt);
}

void loop(void) {
  toggleSampling();
}

void getADC1(void) {
  triggerWrite(2, HIGH);               // set Trigger 2 high as soon as new ADC data is ready
  double newADC = readADC1_from_ISR(); // read ADC voltage
  writeDAC(1, 2.5 * newADC);           // write ADC value to DAC, 2.5 times larger
  triggerWrite(2, LOW);                // set Trigger 2 low when interrupt completes
}
