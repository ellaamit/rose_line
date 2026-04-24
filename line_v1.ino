int Lmotor1 = 9;
int Lmotor2 = 11;
int Rmotor1 = 6;
int Rmotor2 = 5;
int line_pin = A0;

void motgoR(int speed){ // זה לא מחזיר ארך זה רק מקבל משתנה עם זה מקבל משתנה אז זה לא משנה זה עדיין לא מחזיר שום ארך
  if(speed>255){
  speed = 255;
}
  else if(speed<-255){
  speed = -255;

}
if(speed>0){
  analogWrite(Rmotor2, 0);
  analogWrite(Rmotor1, speed);

}
  else if(speed<0){
  analogWrite(Rmotor2, abs(speed));
  analogWrite(Rmotor1, 0);// abs() = פונקציה שעושה ארך מוחלט

}
  else{
    analogWrite(Rmotor2, 0);
    analogWrite(Rmotor1, 0);

}

}

void motgoL(int speed){ // זה לא מחזיר ארך זה רק מקבל משתנה עם זה מקבל משתנה אז זה לא משנה זה עדיין לא מחזיר שום ארך
  if(speed>255){
  speed = 255;

}
  else if(speed<-255){
  speed = -255;

}

if(speed>0){
  analogWrite(Lmotor1, speed);
  analogWrite(Lmotor2, 0);// abs() = פונקציה שעושה ארך מוחלט

}
else if(speed<0){
  analogWrite(Lmotor1, 0);
  analogWrite(Lmotor2, abs(speed));

}
  else{
    analogWrite(Lmotor2, 0);
    analogWrite(Lmotor1, 0);

  }
}
void drive(int speedR, int speedL ){
  motgoL(speedL);
  motgoR(speedR);

}

int readRl() {

  int rl = map(analogRead(line_pin), 0 , 1023 ,0 ,100);
  return rl;

}

int follwing(int sp, int basespeed, int kp){
  int pv = readRl();
  int error = (sp - pv) * kp;
  int speed_lineR = basespeed + error;
  int speed_lineL = basespeed - error;
  if(speed_lineL>255){
    speed_lineL = 255;
  }
  if(speed_lineR>255){
    speed_lineR = 255;
  }
  if(speed_lineL<-255){
    speed_lineL = -255;
  }
  if(speed_lineR<-255){
    speed_lineR = -255;
  }
  drive(speed_lineR, speed_lineL );
  Serial.println(speed_lineR);
  Serial.println("R");
  Serial.println(speed_lineL);
  Serial.println("L");
  return error;
}









void setup() {
  pinMode(Lmotor1, OUTPUT);
  pinMode(Lmotor2, OUTPUT);
  pinMode(Rmotor1, OUTPUT);
  pinMode(Rmotor2, OUTPUT);
  Serial.begin(115200);

}

void loop() {
  // put your main code here, to run repeatedly:
  follwing(30, 30, 2);
}

