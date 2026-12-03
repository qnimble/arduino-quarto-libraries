/*
  Plot data in qControl with adjustable parameters.

  Same as the PlotData example, but the frequency, amplitude and noise amplitude
  of the simulated signal can be changed from qControl.

  More details at https://qnimble.com/Quarto/Tutorials/qControl#editing-variables
*/

#include "qCommand.h"
qCommand qC;
IntervalTimer timer;

const uint16_t dataPoints = 1000;
float dataArray[dataPoints];
SmartData<float*> data(dataArray);

float frequency = 10;
float amplitude = 8;
float noiseAmp = 5;

void setup() {
  qC.assignVariable("Simulation Data", &data);
  qC.assignVariable("Frequency", &frequency);
  qC.assignVariable("Amplitude", &amplitude);
  qC.assignVariable("Noise Amplitude", &noiseAmp);
  timer.begin(generateData, 10); // generate a new data point every 10 µs
}

void loop() {
  qC.readBinary(); // must be in loop to process data for qControl
}

void generateData(void) {
  static float phase = 0;
  phase += 2 * PI * frequency / dataPoints;    // increment phase each time, which sets the frequency
  long randomInt = random(-500, 500);         // random number from -500 to 500
  float noise = randomInt / 1000.0 * noiseAmp; // rescale random number into a float for noise
  float dataPoint = amplitude * sin(phase) + noise; // sine wave plus random noise
  data.setNext(dataPoint);                    // store data in the SmartData object
  if (data.isFull()) {
    phase = 0; // reset phase when the array is full
  }
}
