/*
  Measure the interrupt latency of the Quarto.

  On every rising edge of Trigger 1, gotTrigger pulses Trigger 2. Compare the two
  triggers on an oscilloscope to see the response time. The main loop blinks the
  green LED, does some math and echoes back anything sent over USB, so the
  latency is measured while the Quarto is busy.

  The LED timing uses the millis() pattern; most other examples use protothreads.

  More details at https://qnimble.com/Quarto/AppNotes/InterruptLatency
*/

void setup() {
  triggerMode(2, OUTPUT);                             // use Trigger 2 as output
  enableInterruptTrigger(1, RISING_EDGE, gotTrigger); // run gotTrigger on Trigger 1 rising edge
}

void gotTrigger(void) {
  triggerWrite(2, HIGH);  // set Trigger 2 high when the function starts
  delayNanoseconds(100);  // the function is otherwise too fast to see the pulse on an oscilloscope
  triggerWrite(2, LOW);   // set Trigger 2 low when the function completes
}

void loop() {
  static uint32_t lastRun = 0;
  static int32_t total = 0;

  if (millis() - lastRun >= 500) { // run once every 500 ms
    lastRun += 500;
    toggleLEDGreen();
  }

  total += 324 * (total - 2343); // do some math in the main loop

  while (Serial.available() > 0) {
    char dat = Serial.read(); // read USB data if available
    Serial.print(dat);        // echo data back over USB
  }
}
