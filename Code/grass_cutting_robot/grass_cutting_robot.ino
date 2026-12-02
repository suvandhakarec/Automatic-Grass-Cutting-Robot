/*
 * ============================================================
 *  AUTOMATIC GRASS CUTTING ROBOT
 *  IAMC - Problem Statement 5
 *  L&T EduTech | JECRC University
 *  Team : Suvan Dhakar, Aditya Pal, Anil Saini, Harshit (ECE)
 * ============================================================
 *  Board     : Arduino Uno
 *  Simulator : Wokwi (wokwi.com)
 *
 *  Working:
 *   1. Press START -> blade motor ON (relay), robot moves forward.
 *   2. Ultrasonic sensor (HC-SR04) checks the distance in front.
 *      Obstacle closer than 30 cm -> blade OFF, stop, move back,
 *      turn left or right, and continue cutting.
 *   3. IR edge sensor finds the end of the lawn -> same action,
 *      so the robot stays inside the grass yard.
 *   4. Battery voltage is read on A0. Below 10.5 V the robot
 *      stops and the buzzer gives a warning.
 *   5. Pressing START again stops the robot (emergency stop).
 *   6. LCD (16x2, I2C) shows status, distance and battery.
 * ============================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ---------------- Pin connections ----------------
#define START_BTN    2    // Start / Stop push button
#define BUZZER       3    // Buzzer
#define BLADE_RELAY  4    // Relay module -> blade motor
#define ENA          5    // L298N ENA (left motor speed, PWM)
#define ENB          6    // L298N ENB (right motor speed, PWM)
#define IN1          7    // L298N IN1 (left motor)
#define IN2          8    // L298N IN2 (left motor)
#define TRIG         9    // Ultrasonic TRIG
#define ECHO         10   // Ultrasonic ECHO
#define IN3          11   // L298N IN3 (right motor)
#define IN4          12   // L298N IN4 (right motor)
#define STATUS_LED   13   // On-board LED, ON while cutting
#define BATTERY_PIN  A0   // Battery voltage (through 20k/10k divider)
#define EDGE_SENSOR  A1   // IR edge sensor (LOW = edge of lawn)

// ---------------- Settings ----------------
const int   SAFE_DISTANCE = 30;     // cm
const int   MOTOR_SPEED   = 200;    // PWM value (0 - 255)
const int   TURN_SPEED    = 180;
const float LOW_BATTERY   = 10.5;   // volts

LiquidCrystal_I2C lcd(0x27, 16, 2); // address 0x27, 16x2 LCD

bool robotRunning  = false;         // true after START is pressed
bool cutting       = false;         // true while blade is ON
int  obstacleCount = 0;

// ============================================================
void setup() {
  Serial.begin(9600);

  pinMode(START_BTN, INPUT_PULLUP);  // button connects pin to GND
  pinMode(EDGE_SENSOR, INPUT_PULLUP);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(BLADE_RELAY, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopRobot();
  randomSeed(analogRead(A2));        // for random left / right turns

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Grass Cutter Bot");
  lcd.setCursor(0, 1);
  lcd.print("Press START     ");

  Serial.println("Automatic Grass Cutting Robot Ready");
  Serial.println("Press START button to begin");
}

// ============================================================
void loop() {
  checkStartButton();

  float battery = readBattery();
  int distance  = readDistance();
  showOnLCD(distance, battery);

  if (!robotRunning) {               // robot is OFF
    stopRobot();
    return;
  }

  if (battery < LOW_BATTERY) {       // battery is low
    lowBatteryStop(battery);
    return;
  }

  if (distance < SAFE_DISTANCE) {    // obstacle in front
    Serial.print("Obstacle detected at ");
    Serial.print(distance);
    Serial.println(" cm");
    avoidObstacle();
  }
  else if (digitalRead(EDGE_SENSOR) == LOW) {   // edge of the lawn
    Serial.println("Lawn boundary detected");
    avoidObstacle();
  }
  else {
    moveForward();                   // path is clear, keep cutting
  }

  delay(60);                         // sensor needs ~60 ms gap
}

// ============================================================
//  Button: press once to START, press again to STOP
// ============================================================
void checkStartButton() {
  if (digitalRead(START_BTN) == LOW) {
    delay(50);                                 // debounce
    if (digitalRead(START_BTN) == LOW) {
      robotRunning = !robotRunning;
      if (robotRunning) Serial.println("START pressed - robot running");
      else              Serial.println("STOP pressed - robot stopped");
      while (digitalRead(START_BTN) == LOW);   // wait for release
    }
  }
}

// ============================================================
//  Sensors
// ============================================================
int readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);  // 10 us pulse starts a reading
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 25000);  // echo time in us
  if (duration == 0) return 999;  // no echo = nothing in front
  return duration / 58;                        // convert time to cm
}

float readBattery() {
  int adc = analogRead(BATTERY_PIN);           // 0 - 1023
  float pinVoltage = adc * 5.0 / 1023.0;       // voltage at A0
  return pinVoltage * 3.0;  // divider 20k/10k divides by 3
}

// ============================================================
//  Motor control (L298N)
// ============================================================
void moveForward() {
  if (!cutting) {
    Serial.println("Moving forward - blade ON");
    cutting = true;
  }
  digitalWrite(BLADE_RELAY, HIGH);             // blade motor ON
  digitalWrite(STATUS_LED, HIGH);
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, MOTOR_SPEED);
  analogWrite(ENB, MOTOR_SPEED);
}

void moveBackward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void turnLeft() {                              // L back, R forward
  digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void turnRight() {                             // L forward, R back
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH);
  analogWrite(ENA, TURN_SPEED);
  analogWrite(ENB, TURN_SPEED);
}

void stopMotors() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void stopRobot() {
  stopMotors();
  digitalWrite(BLADE_RELAY, LOW);              // blade motor OFF
  digitalWrite(STATUS_LED, LOW);
  cutting = false;
}

// ============================================================
//  Obstacle / boundary avoidance
// ============================================================
void avoidObstacle() {
  obstacleCount++;
  stopRobot();                                 // blade OFF for safety
  tone(BUZZER, 2000, 150);                     // short beep
  delay(300);

  Serial.println("Moving back");
  moveBackward();
  delay(700);

  if (random(0, 2) == 0) {  // choose a random direction
    Serial.println("Turning left");
    turnLeft();
  } else {
    Serial.println("Turning right");
    turnRight();
  }
  delay(random(500, 1200));  // turn for 0.5 to 1.2 seconds

  stopMotors();
}

// ============================================================
//  Low battery
// ============================================================
void lowBatteryStop(float battery) {
  stopRobot();
  robotRunning = false;
  Serial.print("LOW BATTERY: ");
  Serial.print(battery, 1);
  Serial.println(" V - robot stopped, please charge");

  lcd.setCursor(0, 0);
  lcd.print("LOW BATTERY!    ");
  for (int i = 0; i < 3; i++) {                // 3 warning beeps
    tone(BUZZER, 800, 300);
    delay(500);
  }
}

// ============================================================
//  LCD display
// ============================================================
void showOnLCD(int distance, float battery) {
  lcd.setCursor(0, 0);
  if (battery < LOW_BATTERY) lcd.print("LOW BATTERY!    ");
  else if (!robotRunning)    lcd.print("STATUS: STOPPED ");
  else                       lcd.print("STATUS: CUTTING ");

  lcd.setCursor(0, 1);
  lcd.print("D:");
  if (distance >= 999) lcd.print("---");
  else {
    if (distance < 100) lcd.print(" ");
    if (distance < 10)  lcd.print(" ");
    lcd.print(distance);
  }
  lcd.print("cm B:");
  lcd.print(battery, 1);
  lcd.print("V ");
}
