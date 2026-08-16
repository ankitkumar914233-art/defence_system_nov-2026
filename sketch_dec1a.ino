#include<Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 30, 8);
Servo myservo_2;
long int count = 0;
const int trigpin = 4;
const int echopin = 3;
const int speaker = 5;
long duration;
int distance;
int angle = 0;
int dir   = 1;
bool locked = false;   // new
void setup()
{
  lcd.init();      
  lcd.backlight(); 
  myservo_2.attach(6);
  pinMode(trigpin, OUTPUT);
  pinMode(echopin, INPUT);
  pinMode(speaker, OUTPUT);
  Serial.begin(9600);
}


void loop() {
  
  digitalWrite(trigpin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpin, LOW);
  duration = pulseIn(echopin, HIGH);
  distance = (duration * 0.034 / 2);
  Serial.print(angle);
  Serial.print(",");
  Serial.println(distance);
  delay(10);
  if (!locked) {
    // normal sweep
    myservo_2.write(angle);

    angle += dir;
    if (angle >= 180) {
      angle = 180; dir = -1; 
      }
    if (angle <= 0)   {
      angle = 0;   dir = 1;  
       }
  }

  if (distance <= 30 && !locked) {
    // lock on target once
    if (dir == 1) 
    angle += 1;
    if (dir == -1) 
    angle -= 1;

    if (angle > 180) 
    angle = 180;
    if (angle < 0)  
    angle = 0;

    myservo_2.write(angle);
    locked = true;
    digitalWrite(speaker, HIGH);
    lcd.setCursor(0, 0);
    lcd.print("enemy detected");
    lcd.setCursor(0, 1);
    lcd.print("   FIRE!");           // stop sweeping
  }

  if (distance > 30 && locked) {
    // target gone, resume sweep
    locked = false;
    lcd.init();
    digitalWrite(speaker, LOW);
  }

  delay(5);
}