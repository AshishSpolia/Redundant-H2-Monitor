/* * Project: FBGR Flame detection 
 * By Ashish Spolia (letsChange_30)
 * Logic: Green ONLY for Safe, Red + Buzzer ONLY for Fire
 */

const int flamePin = 2;   
const int greenLed = 8;   
const int redLed = 9;     
const int buzzer = 10;    

void setup() {
  pinMode(flamePin, INPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(redLed, OUTPUT);
  pinMode(buzzer, OUTPUT);
  
  Serial.begin(9600);
}

void loop() {
  int flameStatus = digitalRead(flamePin);

  if (flameStatus == LOW) { // FIRE DETECTED
    digitalWrite(greenLed, LOW);   //  GREEN OFF
    digitalWrite(redLed, HIGH);    // RED ON
    
    // Buzzer Beep Logic
    tone(buzzer, 1000);            
    delay(200);                    
    noTone(buzzer);                
    delay(100); 
    
    Serial.println("ALERT!");
  } 
  else { // SAFE
    digitalWrite(greenLed, HIGH);  // GREEN ON
    digitalWrite(redLed, LOW);     //  RED OFF
    noTone(buzzer);                
  }
}