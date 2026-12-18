#include <Wire.h>

int analogPin = A0; 
int val = 0;       

void setup() {
  Serial.begin(9600);  
  Wire.begin();
}

void loop() {
  int raw = analogRead(analogPin);  
  val = map(raw, 0, 1023, 0, 100);  
  
  Wire.beginTransmission(8); 
  Wire.write(val);         
  Wire.endTransmission();
  Serial.print(val);
  delay(200);
}