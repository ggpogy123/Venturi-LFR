#include <Arduino.h>

const int PIN_START_BTN= 42;
const int PIN_MUX_S0=4;
const int PIN_MUX_S1=5;
const int PIN_MUX_S2=6;
const int PIN_MUX_S3=7;
const int PIN_MUX_SIG=1;
const int PIN_IR_LED_EN=15; 
const int PIN_ML_IN1=16;
const int PIN_ML_IN2=17;
const int PIN_MR_IN1=18;
const int PIN_MR_IN2=8;
const int PIN_ESC=9;
const int ESC_IDLE_US = 1000; 
const int ESC_RUN_US  = 1300;

// tuning values
const int   BASE_SPEED = 140;
const float KP         = 18.0f;
const float KD         = 12.0f;

void writeEscUs(int us) {
  uint32_t duty=(uint32_t)us * 16384 / 20000;
  ledcWrite(PIN_ESC, duty);
}


bool running=false;
const int IR_THRESHOLD=2000;
float lastError=0.0f;

void setup() {
  pinMode(PIN_START_BTN, INPUT_PULLUP);
  pinMode(PIN_MUX_S0, OUTPUT);
  pinMode(PIN_MUX_S1, OUTPUT);
  pinMode(PIN_MUX_S2, OUTPUT);
  pinMode(PIN_MUX_S3, OUTPUT);
  pinMode(PIN_IR_LED_EN, OUTPUT);
  digitalWrite(PIN_IR_LED_EN, HIGH);
  pinMode(PIN_ML_IN1, OUTPUT);
  pinMode(PIN_ML_IN2, OUTPUT);
  pinMode(PIN_MR_IN1, OUTPUT);
  pinMode(PIN_MR_IN2, OUTPUT);
  stopBot();
  ledcAttach(PIN_ESC, 50, 14);
  stopBot();
  delay(2000);
}

void loop() {
  if (digitalRead(PIN_START_BTN)==LOW) {
    delay(30);
    if (digitalRead(PIN_START_BTN)==LOW) {
      running = !running;
      if (!running) {
        stopBot();
      } else {
        lastError=0.0f;
        writeEscUs(ESC_RUN_US);
      }
      while (digitalRead(PIN_START_BTN)==LOW){
         delay(10);
      }
    }
  }

  if (!running) return;

  float error=readLineError();
  float turn=KP * error + KD * (error - lastError);
  lastError=error;

  setMotor(PIN_ML_IN1, PIN_ML_IN2, BASE_SPEED + (int)turn);
  setMotor(PIN_MR_IN1, PIN_MR_IN2, BASE_SPEED - (int)turn);
}


float readLineError() {
  float weightedSum=0.0f;
  int   activeCount=0;

  for (int ch=0; ch<16; ch++) {
    digitalWrite(PIN_MUX_S0, (ch >> 0) & 1);
    digitalWrite(PIN_MUX_S1, (ch >> 1) & 1);
    digitalWrite(PIN_MUX_S2, (ch >> 2) & 1);
    digitalWrite(PIN_MUX_S3, (ch >> 3) & 1);
    delayMicroseconds(5);

    int val=analogRead(PIN_MUX_SIG);
    if (val>IR_THRESHOLD) {
      weightedSum+=(ch - 7.5f);
      activeCount++;
    }
  }

  if (activeCount == 0) return lastError;
  return weightedSum / activeCount;
}


void setMotor(int in1, int in2, int speed) {
  speed=constrain(speed, -255, 255);
  if (speed >= 0) {
    analogWrite(in1, speed);
    analogWrite(in2, 0);
  } else {
    analogWrite(in1, 0);
    analogWrite(in2, -speed);
  }
}

void stopBot() {
  setMotor(PIN_ML_IN1, PIN_ML_IN2, 0);
  setMotor(PIN_MR_IN1, PIN_MR_IN2, 0);
  writeEscUs(ESC_IDLE_US);
}