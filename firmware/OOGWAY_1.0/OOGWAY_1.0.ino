
/*
    Created on: Oct, 2025
    Edited by Julian Prado / julibots__
*/



float mapFloat(float x, float in_min, float in_max, float out_min, float out_max){
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

//  ============================
//  U S E R   V A R I A B L E S
//  ============================

//-------------------SINTONIZACIÓN---------------------------

float kp=8.5;//Ganancia proporcional. Que tan rápido corrige el error.
float kd=4.8;//Ganancia derivativa. Freno dinámico
float kv=0.5; //Freno en curvas 0-1

int velocidad_motores=90;   //Velocidad cricero 0-255
float prom=450; //Umbral


//////////////////////////////////////////////
/*

  P-R-U-E-B-A-S   E-S-T-A-B-L-E-S

  KP=8.1 / KD=4.7 / KV=0.6 / VEL=80
  KP=9.1 / KD=4.7 / KV=0.6 / VEL=100


*/
//////////////////////////////////////////////



//  =========================================
//  R O B O T   C O N N E C T I O N   P I N S
//  =========================================

//  S-E-N-S-O-R   P-I-N-S
#define PIN_SENSORS_S0 A0
#define PIN_SENSORS_S1 A1
#define PIN_SENSORS_S2 A2
#define PIN_SENSORS_S3 A3
#define PIN_SENSORS_COMMON A4

//  M-O-T-O-R   D-R-I-V-E-R   P-I-N-S 
#define PIN_PWM_A 6
#define PIN_PWM_B 5
#define PIN_DIR_A 4
#define PIN_DIR_B 3

//  U-S-E-R  P-I-N-S
#define PIN_BUTTON 11
#define PIN_LED 2
#define PIN_START 8

/////////////////////////////////////////////////////////////

int sensor_posicion[] = {-8, -7, -6, -5, -4, -3, -2, -1, 1, 2, 3, 4, 5, 6, 7, 8};//CADENA PARA ENUMERAR SENSORES

//-----VARIABLES GLOBALES----------
float pos,sensor,snum,posa,p,pa,d,uabs; 
int sensorValue, pwmi,pwmd,u;

int contador=0;
//--------------------------------------




void setup() {

  Serial.begin(115200);

  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_LED,    OUTPUT);
  pinMode(PIN_START,  INPUT);
   
  pinMode(PIN_SENSORS_S0, OUTPUT);
  pinMode(PIN_SENSORS_S1, OUTPUT);
  pinMode(PIN_SENSORS_S2, OUTPUT);
  pinMode(PIN_SENSORS_S3, OUTPUT);
  pinMode(PIN_SENSORS_COMMON, INPUT);

  pinMode(PIN_DIR_A, OUTPUT);
  pinMode(PIN_DIR_B, OUTPUT);
  pinMode(PIN_PWM_A, OUTPUT);
  pinMode(PIN_PWM_B, OUTPUT);


}

void loop() {

  //  P-R-U-E-B-A   M-O-T-O-R-E-S
  /*
  delay(5000);
  setMotors(-100,0);
  delay(2000);
  setMotors(100,0);
  delay(2000);
  setMotors(0,-100);
  delay(2000);
  setMotors(0,100);
  delay(2000);
  setMotors(-100,-100);
  delay(2000);
  setMotors(100,100);
  delay(2000);
  */
  


  while(digitalRead(PIN_START)==LOW){
    digitalWrite(PIN_LED,LOW);
    setMotors(0,0);
  }

  while(digitalRead(PIN_START)==HIGH){
  digitalWrite(PIN_LED,HIGH);

  snum=0;
  sensor=0;



  for (int i = 0; i < 16; i++) {
    digitalWrite(PIN_SENSORS_S0, i & 1);
    digitalWrite(PIN_SENSORS_S1, (i >> 1) & 1);
    digitalWrite(PIN_SENSORS_S2, (i >> 2) & 1);
    digitalWrite(PIN_SENSORS_S3, (i >> 3) & 1);
    delayMicroseconds(10);

    sensorValue = analogRead(PIN_SENSORS_COMMON);
    Serial.print(sensorValue);
    Serial.print("   ");

   /* if (sensorValue < 45) {
    Serial.print(" 1 ");
    Serial.print("   ");
    }
    else{
    Serial.print(" 0 ");
    Serial.print("   ");
    }*/
    if (sensorValue < prom) { // Para linea negra y fondo blanco (<). Para linea blanca y fondo negro (>)
        sensor += sensor_posicion[i];
        snum++;
    }
  }

if(snum>0){
    pos=sensor/snum;
  }
  else{
    if(posa>0){
      pos=8;
    }
    if(posa<0){
      pos=-8;
    }
  }
  
  p=kp*pos;//PROPORCIONAL-->> QUE TAN RÁPIDO CORRIGE EL ERROR
  d=kd*(p-pa); //DERIVATIVA -->> FRENO DINÁMICO
  u=p+d;
  posa=pos;
  pa=p;


      float velAdaptativa = velocidad_motores;
      float deviation = abs(pos);
      float speed_factor = mapFloat(deviation, 0, 8, 1, 0.5); // Ajuste dinámico  //  "  -  ,  -  ,  -  ,  1.6   ,   0.8 " 
      velAdaptativa *= speed_factor;

    velAdaptativa = constrain(velAdaptativa, 0, 255);

  if(u>=0){
            uabs=u;
        }
        else{
            uabs=u*(-1);
        }
        
        pwmi=velAdaptativa-(uabs*kv);
        pwmd=velAdaptativa-(uabs*kv);

  pwmi+=u;
  pwmd-=u;
  


  if(pwmi>255){
    pwmi=255;
  }
  if(pwmi<-255){
    pwmi=-255;
  }
  if(pwmd>255){
      pwmd=255;
    }
    if(pwmd<-255){
      pwmd=-255;
    }



Serial.print(pos);Serial.print("    PWM I: ");
Serial.print(pwmi);Serial.print("    PWM D: ");
Serial.print(pwmd);Serial.println("       ");


  setMotors(pwmi,pwmd);
  }
}









void setMotors(int _pwm_a, int _pwm_b) {
  //  set direction output on motor A
  if (_pwm_a >= 0) {
    digitalWrite(PIN_DIR_A, LOW);  //  forward
  } else if (_pwm_a < 0) {
    digitalWrite(PIN_DIR_A, HIGH);  //  reverse
  }

  //  set direction output on motor B
  if (_pwm_b >= 0) {
    digitalWrite(PIN_DIR_B, HIGH);  //  forward
  } else if (_pwm_b < 0) {
    digitalWrite(PIN_DIR_B, LOW);  //  reverse
  }

  //  update PWM duty on motor drivers
  analogWrite(PIN_PWM_A, abs(_pwm_a));
  analogWrite(PIN_PWM_B, abs(_pwm_b));
}
