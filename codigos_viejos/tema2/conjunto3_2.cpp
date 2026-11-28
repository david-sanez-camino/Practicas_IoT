/*
Haz que la velocidad de apagarse sea diferente,
dependiendo de si se presiona o no el botón
flash, mediante el uso de interrupciones
*/

#include <Arduino.h>

const int ledPin    = LED_BUILTIN; //led
const int buttonPin = 0;  //boton flash

const int PASO = 5;
const uint32_t INTERVALO_LENTO_MS  = 10; //mas lento
const uint32_t INTERVALO_RAPIDO_MS = 1; //mas rapido
const uint32_t DEBOUNCE_MS = 30;

enum Estado { SUBIENDO, BAJANDO };
Estado estadoActual = SUBIENDO;
int brillo = 0;

volatile bool botonPulsado = false;      // compartida ISR <-> loop
volatile uint32_t ultimaInterrupcion = 0;

void ICACHE_RAM_ATTR isrBoton() {
  uint32_t ahora = millis();
  if (ahora - ultimaInterrupcion < DEBOUNCE_MS) return;   // filtro antirrebote
  ultimaInterrupcion = ahora;
  botonPulsado = (digitalRead(buttonPin) == LOW);
}

void manejarSubiendo() {
  brillo += PASO;
  if (brillo >= 1023) { brillo = 1023; estadoActual = BAJANDO; }
}

void manejarBajando() {
  brillo -= PASO;
  if (brillo <= 0) { brillo = 0; estadoActual = SUBIENDO; }
}

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(buttonPin), isrBoton, CHANGE);
}

void loop() {
  static uint32_t ultimoPaso = 0;
  const uint32_t intervalo = botonPulsado ? INTERVALO_RAPIDO_MS : INTERVALO_LENTO_MS;

  if (millis() - ultimoPaso >= intervalo) {
    ultimoPaso = millis();

    switch (estadoActual) {
      case SUBIENDO: manejarSubiendo(); break;
      case BAJANDO:  manejarBajando();  break;
    }
    analogWrite(ledPin, 1023 - brillo);
  }
}