#include <ESP32Servo.h>

Servo servo;

#define trig 18
#define echo 19

#define kp 8
#define ki 0.01
#define kd 8

double priError = 0;
double toError = 0;

void setup() {
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  servo.attach(5);  // GPIO 5 is OK for PWM

  Serial.begin(9600);
  servo.write(50);
}

void loop() {
  PID();
}

long distance() {
  digitalWrite(trig, LOW);
  delayMicroseconds(4);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  long t = pulseIn(echo, HIGH, 30000); // timeout added (30ms)
  long cm = t / 29 / 2;

  Serial.println(cm);
  delay(100);

  return cm;
}

void PID() {
  int dis = distance();
  int setP = 12;

  int error = setP - dis;

  double Pvalue = error * kp;
  double Ivalue = toError * ki;
  double Dvalue = (error - priError) * kd;

  double PIDvalue = Pvalue + Ivalue + Dvalue;

  priError = error;
  toError += error;

  int Fvalue = (int)PIDvalue;

  Fvalue = map(Fvalue, -180, 180, 0, 180);

  if (Fvalue < 0) Fvalue = 0;
  if (Fvalue > 180) Fvalue = 180;

  servo.write(180 - Fvalue);
}