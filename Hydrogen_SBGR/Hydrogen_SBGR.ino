const int mq8Analog = A0;
const int mq8Digital = 8;
const int greenLed = 2;
const int redLed = 3;
const int buzzerPin = 5;

// Safety Thresholds
int analogThreshold = 120; 

void setup() {
  pinMode(mq8Digital, INPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int aVal = analogRead(mq8Analog);
  int dVal = digitalRead(mq8Digital); // Usually LOW when gas is detected

  Serial.print("Analog: "); Serial.print(aVal);
  Serial.print(" | Digital State: "); Serial.println(dVal == LOW ? "TRIGGERED" : "OK");

  // LOGIC: Trigger alarm if Analog is high OR Digital is triggered
  if (aVal > analogThreshold || dVal == LOW) {
    digitalWrite(greenLed, LOW);
    digitalWrite(redLed, HIGH);
    
    // Siren sound
    tone(buzzerPin, 1500, 200);
    delay(200);
    tone(buzzerPin, 1000, 200);
  } else {
    digitalWrite(greenLed, HIGH);
    digitalWrite(redLed, LOW);
    noTone(buzzerPin);
  }
  
  delay(200);
}