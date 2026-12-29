/*
  Project Name : Temperature-Controlled Smart Fan System
  Board        : Arduino Uno
  Sensor       : DHT11
  Display      : 16x2 I2C LCD
  Motor Driver : L298N

  PIN CONNECTIONS
  ---------------
  DHT11 DATA  -> Arduino D7
  L298N ENA   -> Arduino D9 (PWM)
  L298N IN1   -> Arduino D10
  L298N IN2   -> Arduino D11
  LCD SDA     -> Arduino A4
  LCD SCL     -> Arduino A5

  REQUIRED ARDUINO LIBRARIES
  --------------------------
  1. DHT sensor library by Adafruit
  2. Adafruit Unified Sensor
  3. LiquidCrystal I2C

  NOTE
  ----
  Change LCD_ADDRESS from 0x27 to 0x3F if your LCD uses
  the I2C address 0x3F.

  Use a suitable external supply for the fan and motor driver.
  Do not connect a mains-powered AC fan directly to the Arduino.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// -------------------- Pin Definitions --------------------

#define DHT_PIN       7
#define DHT_TYPE      DHT11

#define MOTOR_ENA     9
#define MOTOR_IN1     10
#define MOTOR_IN2     11

// -------------------- Temperature Settings --------------------

const float MEDIUM_TEMPERATURE = 29.0;
const float HIGH_TEMPERATURE   = 32.0;

// PWM values: 0 = OFF, 255 = maximum
const uint8_t LOW_SPEED    = 45;
const uint8_t MEDIUM_SPEED = 100;
const uint8_t HIGH_SPEED   = 255;

// LCD I2C address
const uint8_t LCD_ADDRESS = 0x27;

// -------------------- Object Creation --------------------

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

// -------------------- Fan Control Function --------------------

void setFanSpeed(uint8_t speedValue) {
  if (speedValue == 0) {
    analogWrite(MOTOR_ENA, 0);
    digitalWrite(MOTOR_IN1, LOW);
    digitalWrite(MOTOR_IN2, LOW);
    return;
  }

  // Run the DC fan in the forward direction.
  digitalWrite(MOTOR_IN1, HIGH);
  digitalWrite(MOTOR_IN2, LOW);
  analogWrite(MOTOR_ENA, speedValue);
}

// -------------------- LCD Display Function --------------------

void displayStatus(float temperature, const char *fanStatus) {
  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.write((uint8_t)223);
  lcd.print("C   ");

  lcd.setCursor(0, 1);
  lcd.print("Fan: ");
  lcd.print(fanStatus);
  lcd.print("        ");
}

// -------------------- Setup --------------------

void setup() {
  Serial.begin(9600);

  pinMode(MOTOR_ENA, OUTPUT);
  pinMode(MOTOR_IN1, OUTPUT);
  pinMode(MOTOR_IN2, OUTPUT);

  // Keep the fan OFF during startup.
  setFanSpeed(0);

  dht.begin();

  Wire.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Smart Fan System");
  lcd.setCursor(0, 1);
  lcd.print("Starting...");
  delay(1500);

  lcd.clear();
}

// -------------------- Main Program --------------------

void loop() {
  // DHT11 readings should be taken approximately every 2 seconds.
  float temperature = dht.readTemperature();

  // Check whether the sensor reading is valid.
  if (isnan(temperature)) {
    Serial.println("Error: Failed to read from DHT11 sensor.");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error");
    lcd.setCursor(0, 1);
    lcd.print("Check DHT11");

    setFanSpeed(0);
    delay(2000);
    return;
  }

  uint8_t fanSpeed;
  const char *fanStatus;

  // Select fan speed according to the measured temperature.
  if (temperature > HIGH_TEMPERATURE) {
    fanSpeed = HIGH_SPEED;
    fanStatus = "HIGH";
  } else if (temperature > MEDIUM_TEMPERATURE) {
    fanSpeed = MEDIUM_SPEED;
    fanStatus = "MEDIUM";
  } else {
    fanSpeed = LOW_SPEED;
    fanStatus = "LOW";
  }

  setFanSpeed(fanSpeed);
  displayStatus(temperature, fanStatus);

  // Display readings in the Serial Monitor.
  Serial.print("Temperature: ");
  Serial.print(temperature, 1);
  Serial.print(" C | Fan Speed: ");
  Serial.println(fanStatus);

  delay(2000);
}
