import processing.serial.*;
Serial port;
String[] fingers = {"Thumb", "Index", "Middle", "Ring", "Pinky"}; //list of fingers for text
int[] angles = new int[5]; //empty list of size 5
String status = "RUNNING"; //default running

void setup() {
  size(700, 460);// window size
  String portName = Serial.list()[0]; // serial info and port stuff
  port = new Serial(this, portName, 9600);
  port.bufferUntil('\n');
  textFont(createFont("Monospaced", 13)); //font for text
}

void serialEvent(Serial p) {
  String raw = trim(p.readStringUntil('\n')); //get finger info
  if (raw == null) return;
  String[] rec = split(raw, '\t');
  if (rec.length < 5) return;
  status = rec[0];
  for (int i = 0; i < 4; i++) { //divide into 4. i < 5 and rec.length < 6 to add fifth finger
    int raw_val = int(rec[i + 1]);
    angles[i] = int(map(raw_val, 0, 1023, 0, 180));
  }
  angles[4] = angles[3];//same bc not enough ports. remove this line to add fifth finger
}

void draw() {
  background(20, 22, 28);
  fill(180, 220, 180);
  textSize(15);
  textAlign(LEFT);
  text("ROBOTIC HAND - LIVE MONITOR", 30, 35);
  fill(90, 110, 90);
  textSize(11);
  text("STATUS: " + status, 30, 55);//will say if running or not
  for (int i = 0; i < 5; i++) {
    int x = 30 + i * 130;
    int barHeight = int(map(angles[i], 0, 180, 0, 260));
    fill(35, 40, 48);
    noStroke();
    rect(x, 80, 80, 260, 6);
    color col = lerpColor(color(80, 200, 140), color(220, 80, 80), angles[i] / 180.0);//maps color for middle range grip
    fill(col);
    rect(x, 80 + (260 - barHeight), 80, barHeight, 6);//sets height for grip
    fill(200);
    textSize(12);
    textAlign(CENTER);
    text(fingers[i], x + 40, 360);
    fill(col);
    textSize(11);
    text(angles[i] + "°", x + 40, 378);
  }
  fill(90, 110, 90);
  textSize(11);
  textAlign(LEFT);
  text("Ring + Pinky linked", 30, 420);// remove to add fifth finger
}
