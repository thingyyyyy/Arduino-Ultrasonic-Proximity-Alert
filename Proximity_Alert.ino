#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int trigPin = 10;
const int echoPin = 9;

const int redLED = 5;
const int yellowLED = 4;
const int greenLED = 3;

const int buttonPin = 2;

// System state
bool warningEnabled = true;

// Button debounce
int buttonState = HIGH;
int lastButtonReading = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// Sensor timing
unsigned long lastSensorTime = 0;
const unsigned long sensorInterval = 70;

// Five-sample averaging
float totalDistance = 0;
int validCount = 0;
int sampleCount = 0;

// Turn off every LED
void turnOffLEDs() {
  digitalWrite(redLED, LOW);
  digitalWrite(yellowLED, LOW);
  digitalWrite(greenLED, LOW);
}

// Reset averaging variables
void resetSamples() {
  totalDistance = 0;
  validCount = 0;
  sampleCount = 0;
}

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Distance: ");

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  pinMode(buttonPin, INPUT_PULLUP);

  digitalWrite(trigPin, LOW);
  turnOffLEDs();

  Serial.println("Proximity Alert Started");
}

void loop() {

  // ===== PUSH BUTTON CONTROL =====

  int reading = digitalRead(buttonPin);

  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }

  if (millis() - lastDebounceTime >= debounceDelay) {

    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) {
        warningEnabled = !warningEnabled;

        turnOffLEDs();
        resetSamples();

        if (warningEnabled) {
          Serial.println("System ON");
          lcd.setCursor(0, 0);
          lcd.print("Distance: ");
          lastSensorTime = millis() - sensorInterval;

        } else {
          Serial.println("System OFF");
          lcd.clear();
          lcd.print("System OFF");
        }
      }
    }
  }

  lastButtonReading = reading;

  // Stop measuring when disabled
  if (!warningEnabled) {
    return;
  }

  // Wait until the next measurement
  if (millis() - lastSensorTime < sensorInterval) {
    return;
  }

  lastSensorTime = millis();

  // ===== ULTRASONIC MEASUREMENT =====

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration =
    pulseIn(echoPin, HIGH, 30000UL);

  sampleCount++;

  // Only add valid measurements
  if (duration != 0) {

    float distance = duration * 0.0343 / 2.0;

    totalDistance += distance;
    validCount++;
  }

  // Wait until 5 attempts are complete
  if (sampleCount < 5) {
    return;
  }

  // ===== CALCULATE AVERAGE =====

  if (validCount > 0) {

    float averageDistance =
      totalDistance / validCount;

    Serial.print("Average Distance: ");
    Serial.print(averageDistance, 2);
    Serial.println(" cm");
    lcd.setCursor(0, 1);
    lcd.print("                ");
    lcd.setCursor(0, 1);
    lcd.print(averageDistance, 1);
    lcd.print(" cm");
    // ===== LED WARNING SYSTEM =====

    if (averageDistance < 10) {

      digitalWrite(redLED, HIGH);
      digitalWrite(yellowLED, LOW);
      digitalWrite(greenLED, LOW);

    } else if (averageDistance < 20) {

      digitalWrite(redLED, LOW);
      digitalWrite(yellowLED, HIGH);
      digitalWrite(greenLED, LOW);

    } else {

      digitalWrite(redLED, LOW);
      digitalWrite(yellowLED, LOW);
      digitalWrite(greenLED, HIGH);
    }

  } else {

    Serial.println(" NO ECHO ");

    lcd.setCursor(0, 1);
    lcd.print("NO ECHO ");


    turnOffLEDs();
  }

  // Prepare for the next 5 measurements
  resetSamples();
}
