/*Crea un programa para encender el LED cuando
se presiona el botón y apagarlo cuando se suelta,
pero, esta vez, usando interrupciones*/
#include "Arduino.h"


const int Boton = 0;

void ICACHE_RAM_ATTR miBoton(){
  if(digitalRead(Boton) == LOW){
     digitalWrite(LED_BUILTIN,LOW);
  }
  else{
    digitalWrite(LED_BUILTIN,HIGH);
  }

}

void setup(){
  Serial.begin(115200);
  pinMode(Boton,INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(Boton),miBoton, CHANGE);
}

void loop(){
  
}