# Redundant-H2-Monitor
This project is a high-reliability Hydrogen ($H_2$) leak detection system built on the Arduino Uno R3 platform. Unlike standard tutorials, this implementation utilizes Dual-Path Monitoring
🛡️ OverviewThis project is a high-reliability Hydrogen (H_2) leak detection system built on the Arduino Uno R3 platform. Unlike standard tutorials, this implementation utilizes Dual-Path Monitoring:
Analog Path: Provides real-time concentration levels for trend analysis.
Digital Path: Acts as a hardware-level interrupt using the MQ-8's onboard LM393 comparator for immediate fail-safe triggering.
🚀 FeaturesRedundant Logic: Alarm triggers if either the Analog threshold is breached OR the Digital sensor flag is pulled LOW.Passive Buzzer Siren: Uses PWM frequency sweeping to create a high-decibel "Warble" alarm, more effective than a simple beep.Status Indicators: Visual confirmation via Green (Safe) and Red (Danger) LEDs.Serial Telemetry: Real-time data streaming to the Serial Monitor for calibration.
🛠️ Hardware ComponentsMicrocontroller: Arduino Uno R3Sensor: MQ-8 Hydrogen Gas SensorIndicators: 1x Red LED, 1x Green LED, 2x 220Ω ResistorsAlert: 1x Passive Buzzer (Piezo)Prototyping: Breadboard and Jumper Wires
🔌 Wiring DiagramComponentPin (Arduino)TypeMQ-8 VCC 5V PowerMQ-8 GND GND Ground MQ-8 AO A0 Analog Input MQ-8 DO D8  Digital Input Green LED D2 Output Red LED D3 OutputPassive BuzzerD5PWM Output
