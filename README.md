# Redundant-H2-Monitor
This project is a high-reliability Hydrogen ($H_2$) leak detection system built on the Arduino Uno R3 platform. Unlike standard tutorials, this implementation utilizes Dual-Path Monitoring
🛡️ OverviewThis project is a high-reliability Hydrogen (H_2) leak detection system built on the Arduino Uno R3 platform. Unlike standard tutorials, this implementation utilizes Dual-Path Monitoring:
Analog Path: Provides real-time concentration levels for trend analysis.
Digital Path: Acts as a hardware-level interrupt using the MQ-8's onboard LM393 comparator for immediate fail-safe triggering.
🚀 FeaturesRedundant Logic: Alarm triggers if either the Analog threshold is breached OR the Digital sensor flag is pulled LOW.Passive Buzzer Siren: Uses PWM frequency sweeping to create a high-decibel "Warble" alarm, more effective than a simple beep.Status Indicators: Visual confirmation via Green (Safe) and Red (Danger) LEDs.Serial Telemetry: Real-time data streaming to the Serial Monitor for calibration.
🛠️ Hardware ComponentsMicrocontroller: Arduino Uno R3Sensor: MQ-8 Hydrogen Gas SensorIndicators: 1x Red LED, 1x Green LED, 2x 220Ω ResistorsAlert: 1x Passive Buzzer (Piezo)Prototyping: Breadboard and Jumper Wires
🔌 Wiring DiagramComponentPin (Arduino)TypeMQ-8 VCC 5V PowerMQ-8 GND GND Ground MQ-8 AO A0 Analog Input MQ-8 DO D8  Digital Input Green LED D2 Output Red LED D3 OutputPassive BuzzerD5PWM Output
Below is the code .
/*
 * Project: H2-Sentry Dual-Sense
 * Author: Ashish Spolia
 * Description: Redundant Hydrogen Detection using AO/DO MQ-8 Pins
 */

// Pin Definitions
#define MQ8_ANALOG A0
#define MQ8_DIGITAL 8
#define LED_GREEN 2
#define LED_RED 3
#define BUZZER 5

// Calibration Constants
const int ANALOG_THRESHOLD = 450; 

void setup() {
  pinMode(MQ8_DIGITAL, INPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  
  Serial.begin(9600);
  Serial.println("--- H2-SENTRY SYSTEM ONLINE ---");
}

void loop() {
  int aRead = analogRead(MQ8_ANALOG);
  bool dRead = digitalRead(MQ8_DIGITAL); // Active LOW on most MQ modules

  // Print data for Serial Plotter
  Serial.print("Level:"); Serial.print(aRead);
  Serial.print(","); Serial.print("Threshold:"); Serial.println(ANALOG_THRESHOLD);

  // Logic: Alarm if Analog is high OR Digital is LOW (triggered)
  if (aRead > ANALOG_THRESHOLD || dRead == LOW) {
    triggerAlarm();
  } else {
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);
    noTone(BUZZER);
  }
  delay(100); 
}

void triggerAlarm() {
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_RED, HIGH);
  
  // High-pitched warble for Passive Buzzer
  tone(BUZZER, 2000);
  delay(150);
  tone(BUZZER, 1500);
  delay(150);
}
