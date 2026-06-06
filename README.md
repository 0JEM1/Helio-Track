# HelioTrack ☀️🔋

An Arduino-based solar tracking system designed to optimize renewable energy collection by dynamically shifting orientation toward the strongest light source. The project utilizes Light Dependent Resistors (LDRs) as analog light sensors and an L293D motor driver chip to control a DC motor.

## Features
- **Dynamic Light Tracking:** Compares real-time analog light values from left and right photodiode sensors to determine directional adjustments.
- **H-Bridge Motor Control:** Employs an L293D motor driver to manage bidirectional rotation cleanly without risking power back-feeding to the microcontroller.
- **Proportional Powering:** Intended to scale or toggle motor rotation depending on the light differential between sensors.

## Circuit Pin Mapping
To ensure accurate system tracking, the hardware components are mapped to the Arduino Uno as follows:

### Analog Inputs (Sensors)
- **A0:** Left LDR Sensor (configured with a 10kΩ static pull-down resistor)
- **A1:** Right LDR Sensor (configured with a 10kΩ static pull-down resistor)

### Digital Outputs (L293D Motor Driver)
- **Pin 9 (PWM):** Input 1 (Controls terminal output 1 to the motor)
- **Pin 10 (PWM):** Input 2 (Controls terminal output 2 to the motor)
- *Note: Enable 1&2, Logic Power (VCC1), and Motor Power (VCC2) pins on the L293D chip are bridged directly to the appropriate 5V power rails.*

## Arduino Control Source Code

```cpp
// HelioTrack Solar Tracking Control Script
// Pins assigned based on system hardware layout

const int leftLdrPin = A0;   // Left LDR sensor input
const int rightLdrPin = A1;  // Right LDR sensor input

const int motorPin1 = 9;     // Controls L293D Input 1
const int motorPin2 = 10;    // Controls L293D Input 2

const int threshold = 50;    // Sensitivity dead-zone to prevent constant jittering
int motorSpeed = 150;        // Standard operational speed (PWM value between 0-255)

void setup() {
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  
  Serial.begin(9600);
  Serial.println("HelioTrack Active - Initializing Solar Tracking System...");
}

void loop() {
  // Read current light levels from the analog voltage dividers
  int leftLightLevel = analogRead(leftLdrPin);
  int rightLightLevel = analogRead(rightLdrPin);
  
  // Calculate directional differential
  int lightDifference = leftLightLevel - rightLightLevel;
  
  Serial.print("Left LDR: ");
  Serial.print(leftLightLevel);
  Serial.print(" | Right LDR: ");
  Serial.print(rightLightLevel);
  Serial.print(" | Diff: ");
  Serial.println(lightDifference);

  // Tracking control logic
  if (abs(lightDifference) < threshold) {
    // Light levels are balanced within the dead-zone; halt motor
    digitalWrite(motorPin1, LOW);
    digitalWrite(motorPin2, LOW);
  } 
  else if (lightDifference > 0) {
    // Left side is brighter; rotate motor to track left
    analogWrite(motorPin1, motorSpeed);
    digitalWrite(motorPin2, LOW);
  } 
  else {
    // Right side is brighter; rotate motor to track right
    digitalWrite(motorPin1, LOW);
    analogWrite(motorPin2, motorSpeed);
  }
  
  delay(100); // Stable tracking sample interval
}
