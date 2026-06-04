
int PWM = 6;
int EN_P = 7;

int CLCSHFTPIN = 2;
int Memory = 4;
int DATA_Pin = 8;

int ECHO = 13;
int TRIG = 12;

void FanSpeed(int Speed) {
  Serial.print("Fan speed : ");
  Serial.println(Speed);
  digitalWrite(EN_P, LOW);
  analogWrite(PWM, Speed);

  digitalWrite(Memory, LOW);
  shiftOut(DATA_Pin, CLCSHFTPIN, MSBFIRST, 92);
  digitalWrite(Memory, HIGH);
};

void setup() {
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(PWM, OUTPUT);
  pinMode(EN_P, OUTPUT);
  pinMode(Memory, OUTPUT);
  pinMode(DATA_Pin, OUTPUT);
  pinMode(CLCSHFTPIN, OUTPUT);

  FanSpeed(100);
}

int printType(int v)    { return 1; }
int printType(float v)  { return 2; }
int printType(char v)   { return 3; }
int printType(String v) { return 4; }
int printType(long v) { return 1; }

int Reset = 0;
float ToSetTemp = 30;
void loop() {
  digitalWrite(TRIG, LOW);
  delay(5);

  digitalWrite(TRIG, HIGH);
  delay(15);
  digitalWrite(TRIG, LOW);
  
  long duration = pulseIn(ECHO, HIGH);
  float temperature = duration * 0.0343 / 2;
  temperature = constrain(temperature * 1.25,20,40);
  if (Reset == 1) {
    temperature = ToSetTemp;
  }
  Serial.print("temperature: ");
  Serial.print(temperature);
  Serial.println(" C");
  if (temperature > 31.5) {
    FanSpeed(constrain(temperature*7-40,100,240) + 10);
  }else if (temperature < 28.1) {
    FanSpeed(constrain(temperature*7-40,100,200) - 30);
  } else {
    FanSpeed(constrain(temperature*7-40,100,250)- 15);
  }
  delay(250);
  if (Serial.available() > 0) {
    String incomingByte = Serial.readString();
    incomingByte.trim();
    if (incomingByte == "r" || incomingByte == "R") {
      Reset = 0;
    } else if (incomingByte == "o" || incomingByte == "O") {
      Reset = 1;
    } else if (Reset == 1 && printType(incomingByte.toInt()) == printType(1)) {
      ToSetTemp = incomingByte.toInt();
    }
  }
};
