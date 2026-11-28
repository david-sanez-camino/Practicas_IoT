/*
Cambia el programa para no usar delay() o millis()
para el ajuste de la velocidad de apagarse (es
decir: usa interrupciones del temporizador)
*/
#include <Arduino.h>
#include <Ticker.h>

const int ledPin    = LED_BUILTIN;       // GPIO2
const int buttonPin = 0;                 // GPIO0 (Flash)

const int PASO = 5;
const uint32_t PERIODO_LENTO_MS  = 10;
const uint32_t PERIODO_RAPIDO_MS = 1;
const uint32_t DEBOUNCE_MS = 30;

Ticker fadeTicker;
Ticker debounceTicker;

enum Estado { SUBIENDO, BAJANDO };
volatile Estado estadoActual = SUBIENDO;
volatile int brillo = 0;

volatile bool flagFlanco = false;        // la ISR avisa: hubo un cambio en el pin
volatile bool botonPulsado = false;      // nivel ya filtrado
volatile bool flagVelocidad = false;     // pedir a loop() que reprograme el Ticker

// ---------- Máquina de estados del fundido (llamada por el Ticker) ----------
void manejarSubiendo() {
  brillo += PASO;
  if (brillo >= 1023) { brillo = 1023; estadoActual = BAJANDO; }
}

void manejarBajando() {
  brillo -= PASO;
  if (brillo <= 0) { brillo = 0; estadoActual = SUBIENDO; }
}

void tickFade() {
  switch (estadoActual) {
    case SUBIENDO: manejarSubiendo(); break;
    case BAJANDO:  manejarBajando();  break;
  }
  analogWrite(ledPin, 1023 - brillo);
}

// ---------- Botón ----------
void ICACHE_RAM_ATTR isrBoton() {
  flagFlanco = true;                     // ISR mínima: solo levanta la bandera
}

// Se ejecuta DEBOUNCE_MS después del primer flanco: ya no hay rebotes
void confirmarBoton() {
  botonPulsado = (digitalRead(buttonPin) == LOW);
  flagVelocidad = true;
}

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(buttonPin), isrBoton, CHANGE);
  fadeTicker.attach_ms(PERIODO_LENTO_MS, tickFade);
}

void loop() {
  // 1) Un flanco inició el antirrebote: lanzar el temporizador de un solo disparo
  if (flagFlanco) {
    flagFlanco = false;
    debounceTicker.once_ms(DEBOUNCE_MS, confirmarBoton);
  }

  // 2) Nivel confirmado: reprogramar la velocidad del fundido
  if (flagVelocidad) {
    flagVelocidad = false;
    fadeTicker.detach();
    fadeTicker.attach_ms(botonPulsado ? PERIODO_RAPIDO_MS : PERIODO_LENTO_MS, tickFade);
    Serial.println(botonPulsado ? "Fundido RAPIDO" : "Fundido LENTO");
  }
}