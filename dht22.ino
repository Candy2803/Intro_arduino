#include <RfidDictionaryView.h>

#include <DHT.h>
#include <DHT_U.h>

int red = 7;
int green = 6;
#define dht22 5
#define DHTTYPE DHT22
DHT dht(dht22, DHTTYPE);
float humidity;
float temp;
void setup() {
  // put your setup code here, to run once:
  pinMode(dht22, INPUT);
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  Serial.begin(9600);
  dht.begin();

}

void loop() {
  // put your main code here, to run repeatedly:
  humidity = dht.readHumidity();
  temp = dht.readTemperature();
  Serial.print("Humidity: ");
  Serial.println(humidity);
  Serial.print("Temperature: ");
  Serial.println(temp);
  delay(2000);
  if(temp > 30){
    digitalWrite(red, HIGH);
    digitalWrite(green, LOW);
  }else{
    digitalWrite(green, HIGH);
    digitalWrite(red, LOW);
  }

}
