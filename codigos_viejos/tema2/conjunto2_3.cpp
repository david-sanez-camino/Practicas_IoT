/*Modifica el programa para enviar el estado del
LED al monitor serie cada vez que se produzca
un cambio*/

#include <Arduino.h>

enum Estado{
  Encendido,
  Apagado
};
Estado estadoActual =Apagado;
const int Boton = 0;

void ICACHE_RAM_ATTR miBoton(){
  if(digitalRead(Boton) == LOW){
     digitalWrite(LED_BUILTIN,LOW);
     estadoActual = Encendido;
  }
  else{
    digitalWrite(LED_BUILTIN,HIGH);
    estadoActual = Apagado;
  }


}

void setup(){
  Serial.begin(115200);
  pinMode(Boton,INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(Boton),miBoton, CHANGE);
}

void loop(){
  static Estado estadoAnterior = Apagado;
  if(estadoActual != estadoAnterior){
    estadoAnterior= estadoActual;
    
    if(estadoActual== Encendido){
      Serial.println("Estado encendido del LED");
    }
    else{
      Serial.println("Estado apagado del LED");
    }
  
  }
}