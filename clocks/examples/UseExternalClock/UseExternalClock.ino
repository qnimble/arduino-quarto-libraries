/*
  This example will let you use an external 10 MHz reference, input on Trigger 1,
  to drive all the clocks on the Quarto. To enable, type 'ext on' into the serial
  port. If an external clock is not input, or is not close to 10 MHz, the Quarto
  will use an internal reference instead. The 'ext' command will show the state
  of the clock. Additionally, the green LED will flash when using an external
  reference clock but will flash red when using the internal reference. Type
  'help' for a list of commands.

  Please note that only Quarto's running firmware 1.32.X or higher support this functionality.
  If you are running earlier firmware and want to update, please contact qNimble at
  https://qnimble.com/Contact

*/

#include "qCommand.h"
#include "protothreads.h"
qCommand qC;
IntervalTimer outputClock;

void setup() {
  triggerMode(2, OUTPUT);            // set Trigger 2 as output for 1 MHz clock
  outputClock.begin(doToggle, 1);    // run doToggle every 1 µs

  qC.setDefaultHandler(unknownCommand);
  qC.addCommand("Help", help);
  if (getFirmwareMinorRev() >= 30) {
    qC.addCommand("Ext", extCommand);
  } else {
    qC.addCommand("Ext", notSupported);
  }
}

// Flash green when the external clock is active, red when using the internal reference
ptFunc blinkLED(void) {
  PT_FUNC_START(pt);
  while (true) {
    if (readExtClockActive()) {
      setLED(false, true, false);
    } else {
      setLED(true, false, false);
    }
    PT_SLEEP(pt, 200);
    setLED(false, false, false);
    PT_SLEEP(pt, 200);
  }
  PT_FUNC_END(pt);
}

void loop() {
  qC.readSerial(Serial);
  qC.readSerial(Serial2);
  blinkLED();
}

void doToggle(void) {
  triggerToggle(2);
}

void extCommand(qCommand& qC, Stream& S) {
  if (qC.next() != NULL) {
    bool enable = qC.str2Bool(qC.current());
    useExtClock(enable, 1); // use Trigger 1 as external clock
  }
  if (!readExtClockEnabled()) {
    S.println("External Clock Disabled");
  } else if (readExtClockActive()) {
    S.println("External Clock Enabled and Active");
  } else {
    S.println("External Clock Enabled but not Active");
  }
}

void notSupported(qCommand& qC, Stream& S) {
  S.printf("Firmware Revision: %i.%i.%i does not support using external clock\n", getFirmwareMajorRev(), getFirmwareMinorRev(), getFirmwarePatchRev());
  S.println("If you want to upgrade the Quarto's firmware to support this feature, please contact qNimble");
}

void help(qCommand& qC, Stream& S) {
  S.println("Available commands are:");
  qC.printAvailableCommands(S);
}

void unknownCommand(const char* command, qCommand& qC, Stream& S) {
  S.printf("Unknown command ('%s'). Type 'help' for a list of commands\n", command);
}
