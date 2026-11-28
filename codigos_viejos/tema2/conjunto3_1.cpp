/*
Haz que el LED se encienda y apague
lentamente, con efecto de “fundido”
*/
#include <Arduino.h>

const int ledPin = LED_BUILTIN;//se encuentra el led de la placa
const uint32_t INTERVALO_MS = 5; //tiempo entre efecto fundido y no
const int PASO = 5; 

enum Estado { SUBIENDO, BAJANDO };
Estado estadoActual = SUBIENDO;

int brillo = 0;  //0 = apagado y 1023 maximo encendido

void manejarSubiendo() {
  brillo += PASO;
  if (brillo >= 1023) {
    brillo = 1023;
    estadoActual = BAJANDO; //cambio
  }
}

void manejarBajando() {
  brillo -= PASO;
  if (brillo <= 0) {
    brillo = 0;
    estadoActual = SUBIENDO; //cambio
  }
}

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  static uint32_t ultimoPaso = 0; //conserve valor entre llamadas

  if (millis() - ultimoPaso >= INTERVALO_MS) {
    ultimoPaso = millis();

    switch (estadoActual) {
      case SUBIENDO: manejarSubiendo(); break;
      case BAJANDO:  manejarBajando();  break;
    }
    analogWrite(ledPin, 1023 - brillo);
  }
}