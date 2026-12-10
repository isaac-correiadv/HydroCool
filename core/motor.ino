const int pinoMotor1 = 7;
const int pinoMotor2 = 6;  // Pino digital conectado à base/gate do transistor
const int pinoMotor3 = 5;

void setup() {
  pinMode(pinoMotor1, OUTPUT);
  pinMode(pinoMotor2, OUTPUT);
  PinMode(pinoMotor3, OUTPUT);
}

void loop() {
  digitalWrite(pinoMotor1, HIGH);
  digitalWrite(pinoMotor2, HIGH);
  digitalWrite(pinoMotor3, HIGH);
  delay(2000);                  
}