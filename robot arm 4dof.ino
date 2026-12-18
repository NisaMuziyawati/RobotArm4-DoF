// Robot Arm 4-DoF - Pick and Place (Arduino Uno R3 + 4 Servo)
// Pin: D3=Base(θ1), D5=Shoulder(θ2), D6=Elbow(θ3), D9=Gripper(θ4)
#include <Servo.h>

Servo sBase, sShoulder, sElbow, sGrip;
int cur[4] = {90, 90, 90, 90};

void moveTo(int b, int s, int e, int g, int stepDelay = 15) {
  int tgt[4] = {b, s, e, g};
  bool done = false;
  while (!done) {
    done = true;
    for (int i = 0; i < 4; i++) {
      if (cur[i] < tgt[i]) { cur[i]++; done = false; }
      else if (cur[i] > tgt[i]) { cur[i]--; done = false; }
    }
    sBase.write(cur[0]); sShoulder.write(cur[1]);
    sElbow.write(cur[2]); sGrip.write(cur[3]);
    delay(stepDelay);
  }
}

void setup() {
  sBase.attach(3); sShoulder.attach(5); sElbow.attach(6); sGrip.attach(9);
  moveTo(90, 90, 90, 90);
}

void loop() {
  moveTo(90, 90, 90, 40);     // home, gripper terbuka
  moveTo(45, 60, 110, 40);    // menuju objek
  moveTo(45, 60, 110, 100);   // jepit
  moveTo(45, 100, 80, 100);   // angkat
  moveTo(135, 100, 80, 100);  // putar ke tempat tujuan
  moveTo(135, 60, 110, 100);  // turun
  moveTo(135, 60, 110, 40);   // lepas
  moveTo(90, 90, 90, 40);     // kembali home
  delay(1000);
}
