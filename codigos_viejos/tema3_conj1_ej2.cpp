/*
Construye un terminal SPI de bucle invertido simple
    1) Conecta D6 y D7 (MISO y MOSI)
    2) Programa un master SPI con los siguientes detalles:
    1) Envía datos cada 10ms
    2) Si los datos en el Serial (terminal) están disponibles, envíalos
    3) Si no, envía un dummy 0xFF
    4) Después de cada envío, obtén los datos de vuelta e imprímelos por la
terminal si no son un valor dummy
*/


#include <Arduino.h>  
#include <SPI.h>       // Libreria SPI

const int SS_PIN = 15; // pin esclavo
const uint8_t DUMMY = 0xFF;            // Valor de relleno. Se envia cuando no se escribe nada

const unsigned long PERIODO_MS = 10;   // Cada cuantos ms se hace un envio


enum Estado { ESPERA, TRANSFERENCIA };
Estado estadoActual = ESPERA;          // Estado inicial

unsigned long ultimoEnvio = 0; //guarda el instante del ultimo envio para medir los 10ms sin retardo

void setup() {

  Serial.begin(115200);

  pinMode(SS_PIN, OUTPUT);  //va como salida porq es el q manejamos
  digitalWrite(SS_PIN, HIGH); //esclavo no seleccionado

  SPI.begin(); //inicia el SPI configura SCK,MISO y MOSI en sus respectivos pines
}

void loop() {

  switch (estadoActual) {
    case ESPERA:
        if (millis() - ultimoEnvio >= PERIODO_MS) { //cuenta los ms desde que arranca la placa
            ultimoEnvio = millis();        // marcamos el instante de este envio
            estadoActual = TRANSFERENCIA;  //enviamos a transferencia
        }
      break;

    
    case TRANSFERENCIA: {

      uint8_t aEnviar = DUMMY;                //siempre Dummy excepto que haya algo en el terminal
      if (Serial.available() > 0) {           // se comprueba si hay algo en el terminal
        aEnviar = (uint8_t)Serial.read();     // si lo hay se lee q es
      }

      SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0)); //fija configuracion bus en reloj, envio bit mas significativo, reposo  low

      digitalWrite(SS_PIN, LOW);    //selecciona al esclavo

      uint8_t recibido = SPI.transfer(aEnviar);  //envia el byte por D7 y lo devuelve por D6


      digitalWrite(SS_PIN, HIGH); //deselecciona el esclavo
      SPI.endTransaction();   //libera el bus

      //mostramos el mensaje excepto q sea dummy
      if (recibido != DUMMY) {
        Serial.write(recibido);   //escribe el caracter por terminal
      }

      estadoActual = ESPERA;  //vuevle a estado espera
      break;
    }
  }
}
