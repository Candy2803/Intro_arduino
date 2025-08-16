int green = 5;
int red = 9;
int orange = 3;
void setup() {
  // put your setup code here, to run once:
  pinMode(green, OUTPUT);
  pinMode(red, OUTPUT);
  pinMode(orange, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(green, LOW);
  digitalWrite(red, HIGH);
  digitalWrite(orange, LOW);
  delay(3000);
  digitalWrite(red, HIGH);
  digitalWrite(orange, HIGH);
  digitalWrite(green, LOW);
  delay(2000);
  digitalWrite(green, HIGH);
  digitalWrite(red, LOW);
  digitalWrite(orange, LOW);
  delay(3000);
}
