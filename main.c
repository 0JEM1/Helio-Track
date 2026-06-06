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
