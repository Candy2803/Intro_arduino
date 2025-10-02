#include <Servo.h>

#include <DHT.h>
#include <DHT_U.h>

int servo = 3;
int trig = 8;
int echo = 9;
int gas = 0;
int red = 26;
int orange = 28;
int green = 32;
#define dht22 4
#define DHTTYPE DHT22
DHT dht(dht22, DHTTYPE);
Servo myServo;
int time;
int distance;

void setup() {
  // put your setup code here, to run once:
  pinMode(servo, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(gas, INPUT);
  pinMode(dht22, INPUT);
  pinMode(red, OUTPUT);
  pinMode(orange, OUTPUT);
  pinMode(green, OUTPUT);
  Serial.begin(9600);
  myServo.attach(servo);
  dht.begin();
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(trig, HIGH);
  delay(10);
  digitalWrite(trig, LOW);
  time = pulseIn(echo, HIGH);
  distance = time*0.034/2;
  int gas = analogRead(gas);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();
  
  Serial.print("Distance: ");
  Serial.println(distance);
  delay(1000);
  if(distance < 15){
    digitalWrite(red, HIGH);
    digitalWrite(orange, LOW);
    digitalWrite(green, LOW);
    myServo.write(90);
  }else if(distance > 15 && distance < 30){
    digitalWrite(orange, HIGH);
    digitalWrite(red, LOW);
    digitalWrite(green, LOW);
  }else{
    digitalWrite(green, HIGH);
    digitalWrite(red, LOW);
    digitalWrite(orange, LOW);
    myServo.write(0);
  }
  Serial.print("Gas value: ");
  Serial.println(gas);
  Serial.print("Temperature: ");
  Serial.println(temperature);
  Serial.print("Humidity: ");
  Serial.println(humidity);
}