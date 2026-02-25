#include <Servo.h>

Servo myservo;
const int In1 = 9;
const int In2 = 6;
const int buzzer = 12;
const int trigPin = 7;
const int echoPin = 8;
const int enablePin = 10;
const int pot = A0;
const int soundPin = A2;
long duration;
int distance;


void setup()

{
  // All motor control pins are outputs
  pinMode(In1, OUTPUT);
  pinMode(In2, OUTPUT);

  // Binary Output thingy
  for(int i = 2; i < 6; i++){
  	pinMode(i, OUTPUT);
  }
  myservo.attach(10);
  pinMode(13,INPUT);
  pinMode(buzzer,OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(enablePin,OUTPUT);
  pinMode(pot,INPUT);
  Serial.begin(9600);
  pinMode(soundPin, INPUT);
  
}

void goStraight()
  //run both motors in the same direction

{
  // turn on motor A

  digitalWrite(In1, HIGH);

  digitalWrite(In2, LOW);
}

void stopMotor()
  {
  
  digitalWrite(In1, LOW);

  digitalWrite(In2, LOW);
  }

void loop()

{
  //UltraSonic Sensor
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH); // Measure echo time
  distance = duration *0.034/ 2;

  //Serial.println(distance);
  if (distance < 30){
  digitalWrite(enablePin, HIGH);
  goStraight();
  } else {
  stopMotor();
  }
  // Getting The output from the pot
  int Inpot = analogRead(pot);
  int Outpot = map(Inpot,0,1023,3,61);
  //  Serial.println(Outpot);
  Serial.println(analogRead(soundPin));
  if (analogRead(soundPin) >= 80){
    myservo.write(90); //Writes it to 180 degrees
  }else{
    myservo.write(0);
  }
  // Binary counter
  for(int i = 2; i < 6; i++){
  if((Outpot>>i)%2 == 1){
    digitalWrite(i, HIGH);
  } else {
    digitalWrite(i, LOW);
  }
 }
  // Turns on buzzer when button is pressed
  if (digitalRead(13) == HIGH){
    tone(buzzer, 2000);
  } else {
  	noTone(buzzer);
  }
}
