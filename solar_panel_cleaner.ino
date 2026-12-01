#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Automatic Solar Panel Dust Detection and Cleaning System
// The relay switches a MIST MAKER (not a water pump).

// Arduino Nano / Uno-compatible pin assignments
const byte LDR_PIN   = A0;
const byte SOLAR_PIN = A1;
const byte RELAY_PIN = 7;
const byte SERVO_PIN = 9;
const byte LED_PIN   = 6;

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo wiper;

// Many relay modules are active-LOW. Verify your relay module before use.
const byte RELAY_ON  = LOW;
const byte RELAY_OFF = HIGH;

// Sensor settings
const byte READ_COUNT = 15;             // 15 samples averaged per sensor
const int MIN_LDR_START = 20;
const float MIN_LIGHT_FRACTION = 0.75;

// Voltage divider: two equal 10 kOhm resistors -> multiplier of 2.
// Ensure the voltage at A1 never exceeds the board's allowed input voltage.
const float ADC_REFERENCE_V = 5.0;
const float SOLAR_DIVIDER_RATIO = 2.0;

// Clean when panel voltage is 25% or more below the startup reference.
const float SOLAR_DROP_FRACTION = 0.25;

// Servo positions and wiping cycles: adjust/test for the physical mechanism.
const int CLEAN_START_ANGLE = 0;
const int REST_ANGLE = 120;
const byte WIPE_CYCLES = 6;              // One cycle: 120 degrees then 0 degrees

// Timing
const unsigned long MIST_TIME_MS = 4000;
const unsigned long WIPE_PAUSE_MS = 500;
const unsigned long SETTLE_TIME_MS = 10000;
const unsigned long MONITOR_INTERVAL_MS = 3000;
const byte MAX_CLEANING_ROUNDS = 2;

int ldrReference = 0;
float solarReferenceVoltage = 0.0;

struct Readings {
  int ldrAverage;
  float solarVoltage;
};

Readings readSensors() {
  long ldrTotal = 0;
  long solarTotal = 0;

  for (byte i = 0; i < READ_COUNT; i++) {
    ldrTotal += analogRead(LDR_PIN);
    solarTotal += analogRead(SOLAR_PIN);
    delay(20);
  }

  Readings r;
  r.ldrAverage = ldrTotal / READ_COUNT;

  const float solarAdcAverage = solarTotal / (float)READ_COUNT;
  const float voltageAtA1 = solarAdcAverage * ADC_REFERENCE_V / 1023.0;
  r.solarVoltage = voltageAtA1 * SOLAR_DIVIDER_RATIO;
  return r;
}

bool enoughLight(const Readings &r) {
  return r.ldrAverage >= ldrReference * MIN_LIGHT_FRACTION;
}

void showStatus(const Readings &r, const char *status) {
  lcd.setCursor(0, 0);
  lcd.print("L:");
  lcd.print(r.ldrAverage);
  lcd.print(" V:");
  lcd.print(r.solarVoltage, 1);
  lcd.print("   ");

  lcd.setCursor(0, 1);
  lcd.print(status);
  lcd.print("                ");
}

void cleanPanel() {
  digitalWrite(LED_PIN, HIGH);

  // Mist the panel before wiping. Relay output controls the mist maker.
  digitalWrite(RELAY_PIN, RELAY_ON);
  delay(MIST_TIME_MS);
  digitalWrite(RELAY_PIN, RELAY_OFF);

  // Six complete cycles between 0 and 120 degrees.
  for (byte cycle = 0; cycle < WIPE_CYCLES; cycle++) {
    wiper.write(REST_ANGLE);
    delay(WIPE_PAUSE_MS);
    wiper.write(CLEAN_START_ANGLE);
    delay(WIPE_PAUSE_MS);
  }

  wiper.write(REST_ANGLE);
  digitalWrite(LED_PIN, LOW);
}

void calibrateAtStartup() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Stable light on");
  lcd.setCursor(0, 1);
  lcd.print("panel: calibrate");

  while (true) {
    const Readings r = readSensors();
    if (r.ldrAverage >= MIN_LDR_START) {
      ldrReference = r.ldrAverage;
      solarReferenceVoltage = r.solarVoltage;
      showStatus(r, "Reference saved");
      delay(2000);
      return;
    }
    showStatus(r, "Need more light");
    delay(1000);
  }
}

void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF); // Keep mist maker off during startup

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  wiper.attach(SERVO_PIN);
  wiper.write(CLEAN_START_ANGLE);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  calibrateAtStartup();
  wiper.write(REST_ANGLE);
}

void loop() {
  Readings r = readSensors();

  if (!enoughLight(r)) {
    showStatus(r, "Low light: wait");
    delay(MONITOR_INTERVAL_MS);
    return;
  }

  const float solarThreshold =
      solarReferenceVoltage * (1.0 - SOLAR_DROP_FRACTION);

  if (r.solarVoltage <= solarThreshold) {
    for (byte round = 1; round <= MAX_CLEANING_ROUNDS; round++) {
      showStatus(r, "Misting/wiping");
      cleanPanel();

      showStatus(r, "Settling...");
      delay(SETTLE_TIME_MS);
      r = readSensors();

      if (!enoughLight(r)) {
        showStatus(r, "Light changed");
        delay(MONITOR_INTERVAL_MS);
        return;
      }

      if (r.solarVoltage > solarThreshold) {
        showStatus(r, "Improved");
        delay(2000);
        break;
      }

      if (round == MAX_CLEANING_ROUNDS) {
        showStatus(r, "Still low");
        delay(3000);
      }
    }
  } else {
    showStatus(r, "Monitoring");
  }

  delay(MONITOR_INTERVAL_MS);
}
