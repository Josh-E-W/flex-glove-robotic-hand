#include <Wire.h>
#include <SSD1306Ascii.h>
#include <SSD1306AsciiWire.h>//libraries to use i2c at a4,a5
#define I2C_ADDRESS 0x3C//default ahex address
SSD1306AsciiWire display;
const int but = 2;
const int r = 7;
const int g = 8;
bool stopped = false;
bool lastState = HIGH;
int pulseWidths[5] = {1000,1000,1000,1000,1000};
int angles[5] = {0,0,0,0,0};//default angles are zero
int grip = 0;
const int servos[] = {3,5,6,9,10};//servos on hand in order
unsigned long lastSerial = 0;
unsigned long lastPulse = 0;
unsigned long lastLED = 0;
int oledRow = 0;
int ledState = 0;//inited everything to 0
String fingers[] = {"Th","In","Mi","Ri","Pi"};

void setup() {
  Serial.begin(9600);
  Wire.begin();
  Wire.setClock(400000);//clock for i2c
  for (int i = 0; i < 5; i++) pinMode(servos[i], OUTPUT);//set all servos as out
  pinMode(r, OUTPUT);
  pinMode(g, OUTPUT);//led as out
  pinMode(but, INPUT_PULLUP);//button as in, def high
  for (int i = 0; i < 5; i++) digitalWrite(servos[i], LOW);
  digitalWrite(r, LOW);
  digitalWrite(g, LOW);//set all low by default
  display.begin(&Adafruit128x64, I2C_ADDRESS);
  display.setFont(System5x7);
  display.clear();
  display.println("Hand Ready");//set up time says this on oled
  delay(1000);
  display.clear();// removes above text
}

void loop() {
  bool currentState = digitalRead(but);
  if (lastState == HIGH && currentState == LOW){
    stopped = !stopped;//switched robot stop state on press
  }
  lastState = currentState;
  int sensors[] = {A0, A1, A2, A3};
  for (int i = 0; i < 4; i++) {
    int read = analogRead(sensors[i]);
    pulseWidths[i] = map(read, 0, 1023, 1000, 2250);//servos mapped
    angles[i] = map(pulseWidths[i], 1000, 2250, 0, 100);//angles mapped
  }
  pulseWidths[4] = pulseWidths[3];//remove these two lines and modify loop to i < 5 to add fifth finger
  angles[4] = angles[3];// set 4and5 the same
  int avgPulse = 0;
  for (int i = 0; i < 5; i++) avgPulse += pulseWidths[i];
  avgPulse /= 5;
  grip = map(avgPulse, 1000, 2250, 0, 100);//finds average of angles to define grip values
  unsigned long nowMs = millis();//current time
  if (!stopped) {
    unsigned long nowUs = micros();
    if (nowUs - lastPulse >= 20000) {
      sendAllPulses();
      lastPulse = micros();//runs as long as not stopped
    }
  }
  updateLED(nowMs);
  updateOLEDRow();
  if (nowMs - lastSerial >= 50) {
    Serial.print(stopped ? "STOPPED" : "RUNNING"); Serial.print("\t");
    Serial.print(analogRead(A0)); Serial.print("\t");
    Serial.print(analogRead(A1)); Serial.print("\t");
    Serial.print(analogRead(A2)); Serial.print("\t");//outputs all voltages from flex sensors and whether its running
    Serial.println(analogRead(A3));// change to Serial.print(analogRead(A3)); Serial.print("\t"); and add Serial.println(analogRead(A4)); to add fifth finger
    lastSerial = nowMs;
  }
}

void updateLED(unsigned long nowMs) {
  if (stopped) {
    digitalWrite(r, LOW);
    digitalWrite(g, LOW);
    return;
  }
  if (grip >= 80) {
    digitalWrite(r, HIGH);
    digitalWrite(g, LOW);
    return;
  }
  if (grip <= 20) {
    digitalWrite(r, LOW);
    digitalWrite(g, HIGH);
    return;
  }//grip low=green, high=red, middle is alternating at relative rates
  int interval = map(grip, 20, 80, 500, 100);
  if (nowMs - lastLED >= (unsigned long)interval) {
    ledState = !ledState;
    digitalWrite(r, ledState ? HIGH : LOW);
    digitalWrite(g, ledState ? LOW : HIGH);
    lastLED = nowMs;
  }
}

void updateOLEDRow() {
  switch (oledRow) {
    case 0:// says if stopped or running and grip percent
    display.setCursor(0, 0);
    display.print(stopped ? "STOPPED " : "RUNNING ");
    display.print("G:");
    display.print(grip);
    display.print("%   ");
    break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5: {//case one to 5 are the same
      int i = oledRow - 1;
      display.setCursor(0, i + 1);
      display.print(fingers[i]);
      display.print(":");
      int bars = map(angles[i], 0, 100, 0, 14);
      for (int b = 0; b < 14; b++) {
        display.print(b < bars ? "#" : "-");
      }
      display.print(" ");
      if (angles[i] < 10) display.print(" ");
      display.print(angles[i]);
      display.print("%   ");
      break;//prints relative angles and percents
    }
    case 6: {
      String index   = angles[1] > 50 ? "_" : "|";//ascii hand depending on grip
      String middle = angles[2] > 50 ? "_" : "|";
      String ring    = angles[3] > 50 ? "_" : "|";
      String pinky   = angles[4] > 50 ? "_" : "|";
      String thumb   = angles[0] > 50 ? "]" : "/";
      display.setCursor(0, 6);
      display.print(" ");
      display.print(index);
      display.print(middle);
      display.print(ring);
      display.print(pinky);
      display.print("          ");
      display.setCursor(0, 7);
      display.print(thumb);
      display.print("====     ");
      break;
    }
  }
  oledRow++;
  if (oledRow > 6) oledRow = 0;
}

void sendAllPulses() {//runs each finger its proper amount of time based on angle of flex
  bool done[5] = {false,false,false,false,false};
  int remaining = 5;
  unsigned long start = micros();
  unsigned long timeout = start + 25000;
  for (int i = 0; i < 5; i++) digitalWrite(servos[i], HIGH);
  while (remaining > 0 && micros() < timeout) {
    unsigned long elapsed = micros() - start;
    for (int i = 0; i < 5; i++) {
      if (!done[i] && elapsed >= (unsigned long)pulseWidths[i]) {
        digitalWrite(servos[i], LOW);
        done[i] = true;
        remaining--;
      }
    }
  }
  for (int i = 0; i < 5; i++) digitalWrite(servos[i], LOW);
}
