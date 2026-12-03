/*
  Plot data in qControl.

  Generates a noisy sine wave and streams it to qControl as a plot. Load this
  sketch, open https://qcontrol.qnimble.com in Chrome and select the Quarto.

  More details at https://qnimble.com/Quarto/Tutorials/qControl
*/

#include "qCommand.h"
qCommand qC;
IntervalTimer timer;

const uint16_t dataPoints = 1000;
float dataArray[dataPoints];
SmartData<float*> data(dataArray);

void setup() {
  qC.assignVariable("Simulation Data", &data);
  timer.begin(generateData, 10); // generate a new data point every 10 µs
}

void loop() {
  qC.readBinary(); // must be in loop to process data for qControl
}

void generateData(void) {
  static float phase = 0;
  phase += 2 * PI * 10 / dataPoints;     // increment phase each time, which sets the frequency
  long randomInt = random(-500, 500);   // random number from -500 to 500
  float noise = randomInt / 1000.0 * 5; // rescale random number into a float for noise
  float dataPoint = 8.0 * sin(phase) + noise; // sine wave plus random noise
  data.setNext(dataPoint);              // store data in the SmartData object
  if (data.isFull()) {
    phase = 0; // reset phase when the array is full
  }
}
