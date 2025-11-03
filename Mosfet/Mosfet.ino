uint8_t Q1 = 11;
uint8_t Q2= 10;
uint8_t Q3 = 9;
uint8_t Q4 = 6;
uint8_t sensor_input = 5;
int i=0;
uint8_t clockwisePin= 3;
uint8_t anticlockwisePin = 2;
uint8_t stop = 7;
void setup() {
  // put your setup code here, to run once:
  attachInterrupt(0, clockwise, RISING);
  attachInterrupt(1, anticlockwise, RISING);
  pinMode(Q1,OUTPUT);
  pinMode(Q2, OUTPUT);
  pinMode(Q3,OUTPUT);
  pinMode(Q4, OUTPUT);
  Serial.begin(9600);
  pinMode(sensor_input, INPUT);
  pinMode(A0, INPUT);
  pinMode(A1, INPUT);

  clockwise();
}
void loop() {
  // put your main code here, to run
  if (digitalRead(stop) == 1){
    analogWrite(Q1, LOW);
    analogWrite(Q2, LOW);
    analogWrite(Q3, LOW);
    analogWrite(Q4, LOW);
  }

  Serial.println(analogRead(A1));
  delay(50);
}

void anticlockwise(){ 
  float value = analogRead(A0)/1023.0*255.0;
  analogWrite(Q1, 0);
  analogWrite(Q2, value);
  analogWrite(Q3, value);
  analogWrite(Q4, 0);
  
}
void clockwise(){ 
  float value = analogRead(A0)/1023.0*255.0;

    analogWrite(Q1, value);
  analogWrite(Q2, 0);
  analogWrite(Q3, 0);
  analogWrite(Q4, value);
 }