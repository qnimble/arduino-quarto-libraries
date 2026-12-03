# Quarto Example Style Guide

This guide applies to every example sketch in this repository and to every code
snippet on [qnimble.com](https://qnimble.com/Quarto/). When a tutorial or app note
shows a complete program, the matching example sketch should contain the same
code, so customers see the same thing in the Arduino IDE and on the website.

## Sketch layout

Order a sketch like this:

1. A header comment: what the sketch does, which pins or channels it uses, how to
   interact with it, and a link to the matching docs page.
2. `#include` lines, then global objects (`qCommand qC;`, timers).
3. Constants, then adjustable parameters, then internal state.
4. `setup()`, then `loop()`, then the callbacks and helper functions.

```cpp
/*
  One-paragraph description of the example.

  More details at https://qnimble.com/Quarto/Tutorials/BasicServo
*/

#include "qCommand.h"
qCommand qC;

const uint8_t sampleTime = 2;    // ADC sample period in µs

SmartData<double> setpoint = 0.25; // target ADC voltage

void setup(void) { ... }
void loop(void) { ... }
void getADC1(void) { ... }
```

## Includes

* Use quotes for qNimble libraries: `#include "qCommand.h"`, `#include "protothreads.h"`.
* `qCommand.h` already includes `smartData.h`. Include `smartData.h` directly only
  when a sketch uses SmartData without qCommand.

## Talking to the Quarto: qCommand and qControl

Only call the readers the sketch's description talks about:

* **qControl (the web GUI):** call `qC.readBinary();` in `loop()`.
* **Serial terminal commands:** call `qC.readSerial(Serial);` and, usually,
  `qC.readSerial(Serial2);` in `loop()`.
* A sketch meant for both calls all three.

A sketch that offers serial commands also registers a `Help` command and an
unknown-command handler:

```cpp
qC.setDefaultHandler(unknownCommand);
qC.addCommand("Help", help);
```

```cpp
void help(qCommand& qC, Stream& S) {
  S.println("Available commands are:");
  qC.printAvailableCommands(S);
}

void unknownCommand(const char* command, qCommand& qC, Stream& S) {
  S.printf("Unknown command ('%s'). Type 'help' for a list of commands\n", command);
}
```

## Variables and SmartData

Use a plain variable with `qC.assignVariable("Name", &variable)` when the user only
needs to read or set a value. Use `SmartData` when it adds something:

| Need                                                   | Use                                  |
|--------------------------------------------------------|--------------------------------------|
| Keep a value in range                                  | `x.setLimits(min, max)`              |
| Recompute a derived value (filter alpha, scale factor) | `x.runOnUpdate(recalc)`              |
| Custom validation or coercion                          | `x.setSetter(fn)`                    |
| Value changed by the program that qControl should show | `SmartData<T>`                       |
| Pick from a fixed set of values or names               | `SmartData<Option<T>*>`              |
| Stream arrays or plots to qControl                     | `SmartData<float*>` with `setNext()` |

Prefer `runOnUpdate` or `setLimits` over a hand-written `addCommand` handler that
parses its argument with `atof`. Keep `addCommand` for real actions, such as
`ADCExt on` or `Help`, rather than for setting variables. After setting up a
`runOnUpdate` callback, call it once in `setup()` so the derived value starts out
correct.

## Periodic and background work

* **Default:** protothreads. Write the function as `ptFunc name(void)`, start it with
  `PT_FUNC_START(pt)`, wait with `PT_SLEEP(pt, ms)`, end it with `PT_FUNC_END(pt)`,
  and call it from `loop()`. Never use the deprecated `PT_THREAD(...)` macro.
* **`IntervalTimer`:** for work that needs precise µs timing, such as DDS updates or
  output patterns.
* **`millis()`:** keep it to one or two examples that teach the pattern. When you do
  use it, use the overflow-safe form:

  ```cpp
  static uint32_t lastRun = 0;
  if (millis() - lastRun >= 500) {
    lastRun += 500;
    toggleLEDGreen();
  }
  ```

A standard heartbeat:

```cpp
ptFunc blinkLED(void) {
  PT_FUNC_START(pt);
  while (true) {
    toggleLEDGreen();
    PT_SLEEP(pt, 500);
  }
  PT_FUNC_END(pt);
}
```

In a threaded function, never give a `static` variable a value where it is
declared. Set it in code instead, at the start of the thread, so every run of the
thread (including after `PT_RESTART` or `PT_SPAWN`) starts from the same values.
A value at the declaration is set only once, at boot. The compiler does not warn
about a static that is never set, because statics start at zero, so check this
by eye.

```cpp
static uint32_t i;
static double calc;
calc = 0.1234; // set at the start of every run
for (i = 0; i < 2500000; i++) {
  calc += i * (i + 3);
```

Outside threaded functions (an ADC callback, for example), give a `static`
variable an explicit starting value where it is declared, even when that value is
zero, if its previous value is read (`+=`, a previous sample). Leave the value off
if code always assigns the variable before reading it.

## ADC and DAC callbacks

* Name ADC callbacks `getADC1` to `getADC4`. The first thing a callback does is call
  `readADCx_from_ISR()`.
* Use `writeDAC(channel, volts)`. Use `writeDACx()` or `writeDACxRAW()` only when an
  example is specifically about saving clock cycles.
* Keep ISRs short. Precompute in the ISR whatever the next sample needs (see the
  lock-in example), and move slow work to a protothread or `runOnUpdate`.
* Use `static` locals for state that belongs only to the ISR.

## Numeric types

* Use `double` for calculations. On the Quarto it costs about the same as `float`
  and avoids precision problems (see the *Double vs Float* app note).
* Use `float` (or a raw integer type) for large arrays and for data streamed to
  qControl, where memory or USB bandwidth matters.
* Use fixed-width integer types (`uint8_t`, `uint32_t`) rather than `uint` or
  `unsigned long`.

## Naming and formatting

* Use `camelCase` for variables and functions, including `const` values (`sampleTime`
  rather than `SampleRate` or `SAMPLETIME`). Put units in the comment or the name
  (`filterFreqHz`).
* Indent with two spaces, put the opening brace on the same line, and put a space
  after commas and around binary operators.
* Write comments as `// comment`, with a space after the slashes.
* Name qCommand / qControl variables as readable words (`"Filter Frequency"`), or as
  short words when the variable is meant to be typed (`"Freq"`). In docs pages,
  always use the `cpp` language tag on code fences.
