#include <Wire.h>
#include <Servo.h>

const int wheelPotPin = A0; // Wheel speed potentiometer on Arduino #2
const float MaxRPM = 300.0;

volatile byte BreakValue = 0; // Received from Arduino #1 (0 to 100)
float TargetRPM = 0.0;        // Current wheel RPM
float BikeRPM = 0.0;          // Simulated actual speed of the bicycle
int finalBrake = 0;           // Final 0-100% sent to servo
bool absPulseState = false;   // Toggles servo back and forth during ABS
bool absActive = false;       // Flag indicating whether ABS pulsing is active

Servo myServo;

void setup() {
  Serial.begin(115200);
  Wire.begin(8);                
  Wire.onReceive(receiveEvent); 

  myServo.attach(8);
  myServo.write(0);             

  
  Serial.println("time_ms,bike_rpm,wheel_rpm,slip,lever_pct,servo_brake_pct,abs_active");
}

void loop() {
  delay(60); 

  noInterrupts();
  byte leverInput = BreakValue;
  interrupts();

   
  int potValue = analogRead(wheelPotPin);
  TargetRPM = ((float)potValue * MaxRPM) / 1023.0;

 
  if (TargetRPM > BikeRPM) {
    BikeRPM = TargetRPM; 
  } else {
    BikeRPM -= 3.0;      
    if (BikeRPM < 0.0) BikeRPM = 0.0;
  }
 
  float slip = 0.0;
  if (BikeRPM > 20.0) {  
    slip = (BikeRPM - TargetRPM) / BikeRPM;
  }

  
  if (leverInput > 25 && slip > 0.30) {
    absPulseState = !absPulseState; 
    absActive = true;

    if (absPulseState) {
      finalBrake = 15;         
    } else {
      finalBrake = leverInput; 
    }
  } else {
    // Normal braking 
    finalBrake = leverInput;
    absPulseState = false;
    absActive = false;
  }

   
  int servoAngle = (finalBrake * 180) / 100;
  myServo.write(servoAngle);

  Serial.print(millis());
  Serial.print(',');
  Serial.print(BikeRPM, 2);
  Serial.print(',');
  Serial.print(TargetRPM, 2);
  Serial.print(',');
  Serial.print(slip, 3);
  Serial.print(',');
  Serial.print(leverInput);
  Serial.print(',');
  Serial.print(finalBrake);
  Serial.print(',');
  Serial.println(absActive ? 1 : 0);
}

void receiveEvent(int howMany) {
  while (Wire.available() > 0) {
    BreakValue = Wire.read(); 
  }
}