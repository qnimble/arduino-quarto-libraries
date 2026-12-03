/*
  Print the Quarto's serial number, hardware ID and firmware revision.

  Open the Serial Monitor: the information is printed as soon as the USB serial
  port connects. The blue LED blinks to show the sketch is running.
*/

#include "protothreads.h"

void displayInfo(void) {
  Serial.println("Quarto Device Information");
  Serial.printf("SN: %i\n", getSerialNumber());
  Serial.printf("Device ID: qN-%i.%i.%i\n", getHardwareID(), getHardwareMajorRev(), getHardwareMinorRev());
  Serial.printf("Firmware Revision: %i.%i.%i\n", getFirmwareMajorRev(), getFirmwareMinorRev(), getFirmwarePatchRev());
}

ptFunc showInfo(void) {
  PT_FUNC_START(pt);
  PT_WAIT_UNTIL(pt, Serial); // wait until the serial port is connected
  displayInfo();
  PT_FUNC_END(pt);
}

ptFunc blinkLED(void) {
  PT_FUNC_START(pt);
  while (true) {
    toggleLEDBlue();
    PT_SLEEP(pt, 500);
  }
  PT_FUNC_END(pt);
}

void loop() {
  showInfo();
  blinkLED();
}
