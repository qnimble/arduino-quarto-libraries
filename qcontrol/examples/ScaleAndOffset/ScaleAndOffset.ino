/*
  Scale and offset an analog signal, with a qControl user interface.

  Reads Analog Input 1 every 5 µs (±10 V range), applies a scale and offset,
  writes the result to Analog Output 1 and plots it in qControl. Two read-only
  indicators show the minimum and maximum input voltages that can be applied
  without saturating the output. The sketch sets a default qControl layout.

  More details at https://qnimble.com/Quarto/Examples/qControl
*/

#include "qCommand.h" // loads the qCommand and SmartData libraries
qCommand qC;

const uint16_t dataPoints = 1000;
float dataArray[dataPoints];
SmartData<float*> data(dataArray); // SmartData array of floats to hold the plot data

// Allowed scalings, each with a description
Option<float> scaleOptions[] {
  {0.5, "Divide by 2"},
  {1, "At Scale"},
  {2, "Multiply by 2"},
  {3, "Multiply by 3"}
};

SmartData<Option<float>*> scale(scaleOptions); // must be set to one of scaleOptions
SmartData<float> offset = 0;
SmartData<float> inputMin = 0;
SmartData<float> inputMax = 0;

void setup() {
  configureADC(1, 5, 0, BIPOLAR_10V, getADC1); // have ADC take measurement every 5 µs, ±10 V range

  // Default layout for qControl
  static FLASHMEM const char layout[] = R"""({"0":{"s":{"i":0.1,"a":true,"d":1},"i":"0","x":0,"y":0,"w":3,"h":2,"c":"Scale"},"1":{"s":{"i":0.25,"a":true,"d":2},"i":"1","x":0,"y":2,"w":3,"h":2,"c":"Offset"},"2":{"s":{"d":2},"i":"2","x":8,"y":6,"w":4,"h":1,"c":"InputMax"},"3":{"s":{"d":2},"i":"3","x":3,"y":6,"w":5,"h":1,"c":"InputMin"},"4":{"mw":3,"mh":3,"i":"4","x":3,"y":0,"w":9,"h":6,"c":"Output"}})""";
  qC.setDefaultLayout(layout);

  qC.assignVariable("Scale", &scale);
  qC.assignVariable("Offset", &offset);
  qC.assignVariable("InputMax", &inputMax, true); // read only: an indicator, not a control
  qC.assignVariable("InputMin", &inputMin, true); // read only: an indicator, not a control
  qC.assignVariable("Output", &data);

  offset.setLimits(-10, 10);       // keep offset between -10 V and 10 V
  offset.runOnUpdate(recalcRange); // when offset changes, recalculate the input range
  scale.runOnUpdate(recalcRange);  // when scale changes, recalculate the input range
  recalcRange();                   // set the input range at start
}

void loop() {
  qC.readBinary();        // qControl
  qC.readSerial(Serial2); // qCommand also works over the serial port
}

void recalcRange(void) {
  inputMin = max(-10.0f, (-10.0f - offset) / scale);
  inputMax = min(10.0f, (10.0f - offset) / scale);
}

void getADC1(void) {
  float newADC = readADC1_from_ISR();    // read ADC voltage
  float dac = newADC * scale + offset;   // calculate DAC output
  writeDAC(1, dac);
  data.setNext(dac); // store DAC value for the plot
}
