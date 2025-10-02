int pir = 7;
int led = 8;
int pir_state = LOW;
int value = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(pir, INPUT);
  pinMode(led, OUTPUT);
  Serial.begin(9600);


}

void loop() {
  // put your main code here, to run repeatedly:
  value = digitalRead(pir);
  if(value == HIGH){
    digitalWrite(led, HIGH);
    if(pir_state == LOW){
      Serial.println("Motion Detected!!");
      pir_state = HIGH;
    }
  }else{
    digitalWrite(led, LOW);
    if(pir_state == HIGH){
      Serial.println("Motion ended!!");
      pir_state = LOW;
    }
  }
}
