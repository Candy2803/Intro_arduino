int trigger = 8;
int echo = 9;
int time;
int distance;
void setup() {
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  Serial.begin(9600);

}

void loop() {
  digitalWrite(trigger, HIGH);
  delay(10);
  digitalWrite(trigger, LOW);

  time = pulseIn(echo, HIGH);
  distance = time*0.034/2;
  Serial.print("distance: ");
  Serial.println(distance);
  delay(2000);

}
