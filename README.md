# Arduino Ultrasonic Proximity Alert

An Arduino-based proximity monitoring system that uses an HC-SR04 ultrasonic sensor to measure distance, three LEDs to indicate warning levels, and a 16×2 I²C LCD to display real-time readings.

## Features

- Ultrasonic distance measurement
- Five-sample averaging to reduce measurement fluctuations
- Red, yellow and green LED proximity warnings
- Pushbutton to enable or disable the system
- 16×2 I²C LCD showing distance and system status
- NO ECHO detection for invalid measurements
- Button debouncing using `millis()`

## Hardware

- Arduino Uno
- HC-SR04 ultrasonic sensor
- 16×2 LCD with I²C backpack
- 3 LEDs (red, yellow, green)
- 3 × nominal 230Ω resistors
- Pushbutton
- Breadboard and jumper wires

## Pin Connections

| Component | Arduino Pin |
|---|---|
| HC-SR04 Trig | D10 |
| HC-SR04 Echo | D9 |
| Red LED | D5 |
| Yellow LED | D4 |
| Green LED | D3 |
| Pushbutton | D2 |
| LCD SDA | A4 |
| LCD SCL | A5 |

## Warning Logic

| Measured Distance | Indication |
|---|---|
| Below 15 cm | Red LED |
| 15 to below 25 cm | Yellow LED |
| 25 cm or greater | Green LED |
| No valid echo | All LEDs off, NO ECHO displayed |

## Testing Results

The sensor was tested at seven reference distances between 5 cm and 50 cm.

- **Mean absolute error:** 0.19 cm
- **Maximum observed absolute error:** 0.30 cm
- **Mean absolute percentage error:** 1.07%

These results describe the recorded test points, not guaranteed sensor accuracy across all operating conditions.

## Challenges and Troubleshooting

During development, I encountered and resolved several problems:

- Disconnected breadboard power rails
- Incorrect I²C connections
- LCD display contrast issues
- Leftover characters when updating the LCD
- Incorrect LCD status-message placement after a NO ECHO event

## Skills Demonstrated

Arduino C++, digital input/output, sensor interfacing, I²C communication, conditional logic, sample averaging, button debouncing, basic fault handling and hardware troubleshooting.

## Source Code

The complete Arduino program is available in `Proximity_Alert.ino`.
