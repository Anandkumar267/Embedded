uint8_t Q1 = 11;
uint8_t Q2 = 7;
uint8_t Q3 = 10;
uint8_t Q4 = 9;
uint8_t IN1 = 8;
uint8_t IN2 = 5;
uint8_t ENA = 6;
uint8_t currentPin = A2;
uint8_t offsetVoltage = 0;
uint8_t sensitivity = 66;
bool M1=1;
float W = 2; // distance between left and right tire
float L = 4.5;   // distance between front and rear tire
uint8_t speedPin = A0;
uint8_t steerPin = A4;

void setup() {
  // put your setup code here, to run once:

  pinMode(Q1, OUTPUT);
  pinMode(Q2, OUTPUT);
  pinMode(Q3, OUTPUT);
  pinMode(Q4, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(speedPin, INPUT);
  Serial.begin(9600);
  pinMode(steerPin, INPUT);
  pinMode(currentPin, INPUT);
}
void loop() {
  // put your main code here, to run repeatedly:
  long int rawSteer = analogRead(steerPin);
  long int thetaDeg = map(rawSteer, 0, 1023, 0, 20.0);
  long int V = map(analogRead(speedPin),  0,1023, 0, 255);

  
  if (thetaDeg >10.5){ // left turn
  thetaDeg = thetaDeg -10;
  float theta = 3.14/180*thetaDeg;
  float R = abs(L / tan(theta-10));

  float Rl = abs(R + W/2.0);
  float Rr = abs(R - W/2.0);
  float Vl = V * R/Rl;
  
  float Vr = V * R/Rr;
  Vl = Vl>255?255:Vl;
  Vr = Vr>255?255:Vr;

      Serial.print("Vleft  ");
  Serial.println(Vl);
  Serial.print("Vright  ");
  Serial.println(Vr);
      analogWrite(Q4, Vl);
    analogWrite(Q1, Vl);
    analogWrite(Q2, 0);
    analogWrite(Q3, 0);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW );
  analogWrite(ENA, Vr-1);}
  


  else if (thetaDeg <=10.5 && thetaDeg >=9.5){  
  Serial.print("Vleft  ");
  Serial.println(V);
  Serial.print("Vright  ");
  Serial.println(V);

      analogWrite(Q4, 255);
    analogWrite(Q1, 255);
    analogWrite(Q2, 0);
    analogWrite(Q3, 0);
      digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 254);
  }
  else {
// right turn
  float theta = thetaDeg * PI / 180.0;
  float R = abs(L / tan(10-theta));

  float Rl = abs(R - W/2.0);
  float Rr = abs(R + W/2.0);
  float Vl = V * R/Rl;
  
  float Vr = V * R/Rr;
    Vl = Vl>255?255:Vl;
  Vr = Vr>255?255:Vr;
    Serial.print("Vleft  ");
  Serial.println(Vl);
  Serial.print("Vright  ");
  Serial.println(Vr);

  analogWrite(Q4, Vl);
  analogWrite(Q1, Vl);
  analogWrite(Q2, 0);
  analogWrite(Q3, 0);
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, Vr-1);
  
  }
  delay(200);
  

} 
 