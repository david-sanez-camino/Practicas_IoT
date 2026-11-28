/*Crea un programa en el que cada presión del
botón altera entre el estado 1 y 2 y lo
imprime por el puerto serie*/

#include <Arduino.h>

const int Boton = 0; //este es el flash
enum Estado {Estado1, Estado2};
Estado estadoActual = Estado1;

int lecturaVieja = HIGH; //valor si no se pulsa el boton
void setup(){
  Serial.begin(115200);
  pinMode(Boton , INPUT_PULLUP);
  Serial.println(" estado inicial: 1");
}

void loop(){
  int valor_ultimo = digitalRead(Boton);

  if(valor_ultimo == LOW && lecturaVieja ==HIGH){
    switch (estadoActual){
      case Estado1:
        estadoActual = Estado2;
        Serial.println(" estado: 2");
        break;


      case Estado2:
        estadoActual = Estado1;
        Serial.println(" estado: 1");
        break;
    }
  }
  lecturaVieja = valor_ultimo;
}