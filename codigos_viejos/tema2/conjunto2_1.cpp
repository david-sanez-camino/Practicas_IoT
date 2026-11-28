/**
 * Blink
 *
 * Turns on an LED on for one second,
 * then off for one second, repeatedly.
 */
/*
Cambia el ejercicio inicial de blinky para usar
timer interrupts
*/
#include "Arduino.h"
#include <Ticker.h>

//#define LED_BUILTIN

Ticker ticker;
void parpadea(){
  digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
  
}
void setup()
{
    Serial.begin(115200);

  // initialize LED digital pin as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  ticker.attach_ms(1000, parpadea);
}

void loop()
{
 
}
