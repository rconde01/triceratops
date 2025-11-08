#include <avr/sleep.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <DFRobot_DF1201S.h>
#include <math.h>

#define BUTTON_LED_PIN 9
#define BUTTON_PIN 2
#define MOTOR_PIN 11
#define MOTOR_PWM 50

DFRobot_DF1201S DF1201S;
volatile bool woke = false;

// ISR runs when button pulls SDA low
void wakeISR() {
  woke = true;
}

void sleepBeetle() {
  // attach interrupt right before sleeping, in case it changed
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), wakeISR, FALLING);

  set_sleep_mode(SLEEP_MODE_PWR_DOWN);  // deepest sleep
  cli();                 // no interruptions while we prepare
  sleep_enable();
  sei();                 // now allow interrupts so we can wake
  sleep_cpu();           // zzz...

  // --- we wake up here ---
  sleep_disable();
  detachInterrupt(digitalPinToInterrupt(BUTTON_PIN));
}

void setup(void)
{
  // Delay so we can upload before we go to sleep
  delay(10000);

  pinMode(BUTTON_LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN,INPUT_PULLUP);
  pinMode(MOTOR_PIN, OUTPUT);

  Serial.begin(115200);
  Serial1.begin(115200);

  while (!DF1201S.begin(Serial1)) {
    Serial.println("Init failed, please check the wire connection!");
    delay(1000);
  }

  delay(2000);

  DF1201S.setPrompt(false);
  DF1201S.setVol(25);
  DF1201S.switchFunction(DF1201S.MUSIC);
  DF1201S.setPlayMode(DF1201S.SINGLE);
  DF1201S.setLED(false);
  DF1201S.disableAMP();

  Serial.println("VOL = " + String(DF1201S.getVol()));     
  Serial.println("Playmode = " + String(DF1201S.getPlayMode()));  
  Serial.println("Current File# = " + String(DF1201S.getCurFileNumber()));  
  Serial.println("Total Files = " + String(DF1201S.getTotalFile()));
}

void loop()
{
  sleepBeetle();
  DF1201S.enableAMP();
  analogWrite(MOTOR_PIN, MOTOR_PWM);
  DF1201S.playFileNum(1);

  auto const steps = 1000;

  for (int i = 0; i < steps; i++) {
    auto t = 4*i/(steps - 1.0);
    auto brightness = static_cast<int>(255.0*0.5*(1.0 + sin(2*M_PI*t - M_PI/2)));

    analogWrite(BUTTON_LED_PIN, brightness);
    delay(5);
  }

  DF1201S.disableAMP();
  analogWrite(MOTOR_PIN, 0);
}