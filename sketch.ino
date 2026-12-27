// Water Tank Level Monitoring System
// Sensor : HC-SR04 ultrasonic (mounted at the top of the tank)
// Outputs: relay (pump), buzzer (alarm), 16x2 I2C LCD

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const byte TRIG_PIN   = 9;
const byte ECHO_PIN   = 10;
const byte RELAY_PIN  = 7;
const byte BUZZER_PIN = 8;

// Many real relay modules are active LOW. If yours is, swap these two.
const byte RELAY_ON  = HIGH;
const byte RELAY_OFF = LOW;

const float TANK_HEIGHT_CM = 100.0;  // distance from sensor to tank bottom
const int PUMP_ON_LEVEL  = 20;       // % : start filling
const int PUMP_OFF_LEVEL = 90;       // % : stop filling
const int LOW_ALARM      = 10;       // %
const int HIGH_ALARM     = 95;       // %
const unsigned long READ_INTERVAL_MS = 500;

LiquidCrystal_I2C lcd(0x27, 16, 2);

bool pumpOn = false;
unsigned long lastRead = 0;

// Returns distance in cm, or -1 if no echo was received
float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000UL);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2.0;
}

void setPump(bool on) {
  pumpOn = on;
  digitalWrite(RELAY_PIN, on ? RELAY_ON : RELAY_OFF);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  setPump(false);

  lcd.init();
  lcd.backlight();
  lcd.print("Water Level Mon.");
  delay(1000);
  lcd.clear();
}

void loop() {
  if (millis() - lastRead < READ_INTERVAL_MS) return;
  lastRead = millis();

  float distance = readDistanceCm();

  if (distance < 0) {            // sensor fault: fail safe
    setPump(false);
    noTone(BUZZER_PIN);
    lcd.setCursor(0, 0);
    lcd.print("Sensor error    ");
    lcd.setCursor(0, 1);
    lcd.print("Pump: OFF       ");
    Serial.println("Sensor error, pump OFF");
    return;
  }

  int level = (TANK_HEIGHT_CM - distance) / TANK_HEIGHT_CM * 100.0;
  level = constrain(level, 0, 100);

  // Two thresholds (hysteresis) stop the relay from chattering
  if (level <= PUMP_ON_LEVEL)       setPump(true);
  else if (level >= PUMP_OFF_LEVEL) setPump(false);

  if (level <= LOW_ALARM || level >= HIGH_ALARM) tone(BUZZER_PIN, 1000);
  else noTone(BUZZER_PIN);

  char line[17];
  snprintf(line, sizeof(line), "Level: %3d%%     ", level);
  lcd.setCursor(0, 0);
  lcd.print(line);
  lcd.setCursor(0, 1);
  lcd.print(pumpOn ? "Pump: ON        " : "Pump: OFF       ");

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm, Level: ");
  Serial.print(level);
  Serial.print(" %, Pump: ");
  Serial.println(pumpOn ? "ON" : "OFF");
}
