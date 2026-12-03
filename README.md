# Arduino Example Programs for the Quarto

Reference and sample Arduino programs for the [qNimble](https://qnimble.com) Quarto.
In the Arduino IDE they are under **File > Examples**.

See the [Quarto documentation](https://qnimble.com/Quarto/) for more details on
the Quarto and its functions. Examples are written to the [style guide](STYLE.md).
When a docs page shows a complete program, the matching example below contains
the same code.

| Library        | Example                         | Docs page |
|----------------|---------------------------------|-----------|
| Servo          | PID_Servo_1CH                   | [Basic PID Servo](https://qnimble.com/Quarto/Tutorials/BasicServo) |
| Servo          | PID_Servo_IntegratorHold        | [Basic PID Servo: Integrator Hold](https://qnimble.com/Quarto/Tutorials/BasicServo#feature-integrator-hold) |
| Servo          | PID_Servo_2CH, PID_Servo_4CH    | Same PID loop on several channels |
| Servo          | PID_Servo_FullFeature           | PID servo adjustable from qControl or serial |
| Filters        | AnalogFilter                    | [Analog Filter](https://qnimble.com/Quarto/Tutorials/AnalogFilter#code) |
| Filters        | AnalogFilter_Adjustable         | [Analog Filter: Adjustable Settings](https://qnimble.com/Quarto/Tutorials/AnalogFilter#adjustable-settings) |
| Lock In        | Basic_LockIn                    | [Lock-in Amplifier](https://qnimble.com/Quarto/AppNotes/LockIn) |
| Demos          | Demo-LockIn, Demo-AnalogFilter  | Demo versions of the lock-in and filter |
| qControl       | PlotData, AdjustableParameters  | [qControl Tutorial](https://qnimble.com/Quarto/Tutorials/qControl) |
| qControl       | ScaleAndOffset                  | [qControl Example](https://qnimble.com/Quarto/Examples/qControl) |
| Analog Output  | OutputPatternOnTrigger          | [Pulsed Output Waveform](https://qnimble.com/Quarto/Examples/Pulsed_Output) |
| Analog Output  | DualChannelDDS (+ variants)     | DDS from an IntervalTimer |
| Clocks         | UseExternalClock, UseExternalADCClock, OnDemandADCTrigger | [External Clocks](https://qnimble.com/Quarto/Functions/ExternalClocks) |
| Misc           | TriggerLatency                  | [Interrupt Latency](https://qnimble.com/Quarto/AppNotes/InterruptLatency) |
| Misc           | DeviceInfo, QuartoUpdater       | Device information and firmware updates |
| qProtothreads  | Blink, DependentBlink, ProcessData, ProcessDataWithRestart, ProcessDataWithSpawn | [Threading Tutorial](https://qnimble.com/Quarto/Tutorials/Threads) |
| qCommand       | SimpleUsage                     | [Serial Commands](https://qnimble.com/Quarto/Tutorials/SerialCommands) |
