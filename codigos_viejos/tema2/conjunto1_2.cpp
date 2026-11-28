/*Crear un programa para encender el LED
cuando se presiona el botón y apagarlo
cuando se suelta, considerando la salida del
led como una consecuencia del estado
actual.
*/
#include <Arduino.h>

const int Boton = 0;


enum Estado { apagado, encendido };
Estado estadoActual = apagado;

void setup() {
  Serial.begin(115200);
  pinMode(Boton, INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); 
}

void loop() {
  bool pulsado = (digitalRead(Boton) == LOW);


  switch (estadoActual) {
    case apagado:
      if (pulsado) { 
        estadoActual = encendido; 
        Serial.println("Estado: encendido"); 
      }
      break;
    case encendido:
      if (!pulsado) { 
        estadoActual = apagado; 
        Serial.println("Estado: apagado");
      }
      break;
  }

  if(estadoActual==encendido){
    digitalWrite(LED_BUILTIN,LOW);
  }
  else{
    digitalWrite(LED_BUILTIN, HIGH);
  }
}