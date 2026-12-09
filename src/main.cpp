/*offsets: 4998 -5016 9842 -43 65 37
// Tema 3 Conjunto 2
1) Toma una muestra cada 10 ms de un LDR conectado y
ajusta el brillo del LED en consecuencia. (menos luz
ambiental à más luz del led)
2) Envía las lecturas del sensor a la consola serie USB cada
segundo en modo non-blocking.
3) Si el nivel de luz es demasiado bajo (menos de 512 ADC de
lectura) y hay movimiento (desde el módulo MPU), active un
mensaje de alarma a través del serial.
La resistencia LDR que usamos en el laboratorio es cercana a cero
cuando hay plena luz y hasta 10 MOhm cuando está en total oscuridad.
*/

#include <Arduino.h>
#include <Wire.h> //bus I2C q usa el MPU
#include <Ticker.h>
#include "I2Cdev.h" //librerias del MPU
#include "MPU6050.h"  //librerias del MPU


const uint8_t PIN_LDR = A0;
const uint8_t PIN_LED = 2; 
const uint8_t PIN_SDA = D2; //linea de datos I2C comunicacion de registros y datos movimiento
const uint8_t PIN_SCL = D1; //linea de reloj con esto mpu sabe cuando leer y escribir

const uint32_t PERIODO_MUESTREO_MS = 10;
const uint32_t PERIODO_ENVIO_MS    = 1000;

const int ADC_MAX = 1023; //tiene 10 bits posibles = 1024 valores posibles para convertir la luz
const int PWM_MAX = 1023; //brillo del led maximo
const int UMBRAL_LUZ = 512; //poca luz si es mas bajo

const long UMBRAL_ACEL = 1500; //umbral de aceleracion MPU
const long UMBRAL_GIRO = 1000; //umbral de giro MPU


enum Estado { ESPERA, MUESTREO_LUZ, MUESTREO_MOVIMIENTO, ALARMA, ENVIO };
Estado estadoActual = ESPERA;


Ticker tickerMuestreo;
Ticker tickerEnvio;

volatile bool tocaMuestrear = false;
volatile bool tocaEnviar    = false;

//funciones de rutna q ejecutan  cda 10 y cada 1000
void isrMuestreo() { tocaMuestrear = true; }
void isrEnvio()    { tocaEnviar = true; }

// declaracion sensor con variables para el arranque
MPU6050 sensor;
int luz = 0;
int brillo = 0;
int16_t axAnt = 0, ayAnt = 0, azAnt = 0;
bool hayReferencia = false;
bool alarmaPendiente = false;
bool alarmaPermitida = true;


//envia mensaje al Serial solamente si coje en el buffer (para todos los casos de luz, no luz, alarma...)
bool enviarSinBloquear(const char *texto) {
  size_t n = strlen(texto);
  if ((size_t)Serial.availableForWrite() < n)
    return false;
  Serial.write(texto, n);
  return true;
}



//decide que se hace 
void manejarEspera() {
  if (tocaMuestrear) {
    tocaMuestrear = false;
    estadoActual = MUESTREO_LUZ;
  } else if (alarmaPendiente) {
    estadoActual = ALARMA;
  } else if (tocaEnviar) {
    estadoActual = ENVIO;
  }
}

//Apartado 1
//Leer el LDR y ajustar LED dependiendo luz
void manejarMuestreoLuz() {
  int lectura = analogRead(PIN_LDR); //lee tension de A0 0-1023
  luz = constrain(lectura, 0, ADC_MAX); //fuerza el rango por si acaso
  brillo = map(luz, 0, ADC_MAX, PWM_MAX, 0); //si hay mucho brillo LDR entonces brillo 0 en LED (se pone el inverso)
  analogWrite(PIN_LED, PWM_MAX - brillo);  //iluminamos el led se resta porq led placa es contra mas alto mas bajo
  estadoActual = MUESTREO_MOVIMIENTO;
}

//Leer MPU6050 y ver q condicion tenemos
void manejarMuestreoMovimiento() {
  //variables para guardar la medida de cada eje a=aceleracion y g= giro
  int16_t ax, ay, az, gx, gy, gz;
  sensor.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  //calcula cuanto cambia la aceleracion 
  long cambioAcel = labs((long)ax - axAnt) + labs((long)ay - ayAnt) + labs((long)az - azAnt);
 
  //suma valores absolutos ed cada eje no se compara porq no hace falta porq ya mide una velocidad
  long giro = labs((long)gx) + labs((long)gy) + labs((long)gz);

  //actualizamos los antiguos
  axAnt = ax;
  ayAnt = ay;
  azAnt = az;
  
  //decide si hay movimieno
  bool movimiento = hayReferencia && (cambioAcel > UMBRAL_ACEL || giro > UMBRAL_GIRO);
  hayReferencia = true; //ya hay una muestra anterior para comparar

  //ver si cumple condicion de alarma con poca luz
  if (luz < UMBRAL_LUZ && movimiento && alarmaPermitida) {
    //para q no pase a otro bucle sino q sepa q tiene q dar la alarma
    alarmaPendiente = true;
    alarmaPermitida = false;
  }
  estadoActual = alarmaPendiente ? ALARMA : ESPERA;
}


//mensaje alarma 
void manejarAlarma() {
  char msg[64];
  snprintf(msg, sizeof(msg), "*** ALARMA: movimiento con poca luz (ADC=%d) ***\r\n", luz);
  if (enviarSinBloquear(msg)){
    alarmaPendiente = false;
  }
  estadoActual = ESPERA;
}


//lectura del LDR y mostrar en Serial monitor
void manejarEnvio() {
  char msg[48];
  snprintf(msg, sizeof(msg), "Luz: %4d ADC | LED: %3d %%\r\n", luz, brillo * 100 / PWM_MAX);
  if (enviarSinBloquear(msg)) {
    tocaEnviar = false;
    alarmaPermitida = true;
  }
  estadoActual = ESPERA;
}

void setup() {
  Serial.begin(115200);

  analogWriteRange(PWM_MAX); //rango de escritura 0-1023
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH); //led apagafo

  Wire.begin(PIN_SDA, PIN_SCL); //Comunicacion I2C
  sensor.initialize(); //inicializamos sensor MPU6050

  //offsets del MPU6050
  sensor.setXAccelOffset(4998);
  sensor.setYAccelOffset(-5014);
  sensor.setZAccelOffset(9844);
  sensor.setXGyroOffset(-43);
  sensor.setYGyroOffset(64);
  sensor.setZGyroOffset(38);

  //declaracion de las funciones q interrumpen y cuando se ejecutan
  tickerMuestreo.attach_ms(PERIODO_MUESTREO_MS, isrMuestreo);
  tickerEnvio.attach_ms(PERIODO_ENVIO_MS, isrEnvio);
}

void loop() {
  switch (estadoActual) {
    case ESPERA:
      manejarEspera();
      break;
    case MUESTREO_LUZ:
      manejarMuestreoLuz();
      break;
    case MUESTREO_MOVIMIENTO:
      manejarMuestreoMovimiento();
      break;
    case ALARMA:
      manejarAlarma();
      break;
    case ENVIO:
      manejarEnvio();
      break;
  }
}