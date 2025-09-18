// Project: IoT-Based Smart Blind Shoe for Navigation Assistance
// Author: [Your Name Here]
// Date: Jan-Mar 2023

// This code implements an obstacle detection system for visually impaired individuals
// using an ultrasonic sensor, a buzzer, and a vibration motor.
// It runs on an Arduino Nano microcontroller.

// --- Pin Definitions ---
const int trigPin = 9;      // Trigger pin for the HC-SR04 Ultrasonic Sensor
const int echoPin = 10;     // Echo pin for the HC-SR04 Ultrasonic Sensor
const int buzzerPin = 7;    // Digital pin connected to the positive leg of the buzzer
const int vibMotorPin = 8;  // Digital pin connected to the input of the vibration motor driver (e.g., transistor base)

// --- Configuration Constants ---
// Minimum distance in centimeters at which an obstacle should trigger an alert.
// Adjust this value based on desired sensitivity.
const int minDistance = 50; // centimeters

// --- Setup Function ---
// This function runs once when the Arduino board starts up or is reset.
void setup() {
  // Configure the ultrasonic sensor pins.
  // trigPin sends out sound waves, so it's an OUTPUT.
  pinMode(trigPin, OUTPUT);
  // echoPin receives reflected sound waves, so it's an INPUT.
  pinMode(echoPin, INPUT);

  // Configure the output pins for the feedback devices.
  // buzzerPin controls the buzzer, so it's an OUTPUT.
  pinMode(buzzerPin, OUTPUT);
  // vibMotorPin controls the vibration motor, so it's an OUTPUT.
  pinMode(vibMotorPin, OUTPUT);

  // Initialize serial communication for debugging purposes.
  // This allows you to view distance readings in the Arduino IDE's Serial Monitor.
  Serial.begin(9600); // Sets the baud rate to 9600 bits per second.
}

// --- Loop Function ---
// This function runs repeatedly as long as the Arduino is powered.
void loop() {
  // Variables to store the duration of the ultrasonic pulse and the calculated distance.
  long duration; // Stores the time taken for the sound wave to return (in microseconds).
  int distance;  // Stores the calculated distance to the obstacle (in centimeters).

  // --- Step 1: Trigger the Ultrasonic Sensor ---
  // Ensure the trigPin is LOW for a brief moment to clear any previous state.
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2); // Small delay to ensure a clean pulse.

  // Send a 10-microsecond HIGH pulse from the trigPin.
  // This causes the ultrasonic sensor to emit a sound wave.
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10); // The pulse duration.
  digitalWrite(trigPin, LOW); // Turn off the trigger.

  // --- Step 2: Measure the Echo Pulse Duration ---
  // Measure the duration of the HIGH pulse on the echoPin.
  // This duration represents the time it took for the sound wave to travel to the obstacle and return.
  duration = pulseIn(echoPin, HIGH);

  // --- Step 3: Calculate the Distance ---
  // Calculate the distance in centimeters.
  // The speed of sound in air is approximately 343 meters/second, or 0.0343 cm/microsecond.
  // Since the sound travels to the object and back, we divide the total travel time by 2.
  // Distance (cm) = (duration (microseconds) * 0.034 cm/microsecond) / 2
  distance = duration * 0.034 / 2;

  // --- Step 4: Debugging Output (Optional) ---
  // Print the measured distance to the Serial Monitor.
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // --- Step 5: Provide User Feedback Based on Distance ---
  // Check if the detected obstacle is within the predefined minimum distance.
  if (distance <= minDistance) {
    // If an obstacle is detected (distance is too close):
    // Turn on the buzzer to provide an auditory alert.
    digitalWrite(buzzerPin, HIGH);
    // Turn on the vibration motor to provide haptic feedback.
    digitalWrite(vibMotorPin, HIGH);
  } else {
    // If no obstacle is detected (distance is safe):
    // Turn off the buzzer.
    digitalWrite(buzzerPin, LOW);
    // Turn off the vibration motor.
    digitalWrite(vibMotorPin, LOW);
  }

  // --- Step 6: Loop Delay ---
  // A small delay to stabilize sensor readings and prevent rapid, continuous triggering.
  delay(100); // Wait for 100 milliseconds before the next measurement cycle.
}
