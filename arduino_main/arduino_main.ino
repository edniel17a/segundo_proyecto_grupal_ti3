
#include <DHT.h>

// =============================
// PINES
// =============================
#define DHT_IZQ_PIN 2
#define DHT_DER_PIN 3
#define LM35_PIN A0

#define LED_VERDE 5
#define LED_AZUL 6
#define LED_ROJO 7
#define BUZZER_PIN 4

// =============================
// DHT11
// =============================
#define DHTTYPE DHT11

DHT dhtIzq(DHT_IZQ_PIN, DHTTYPE);
DHT dhtDer(DHT_DER_PIN, DHTTYPE);

void setup() {

  Serial.begin(9600);

  dhtIzq.begin();
  dhtDer.begin();

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AZUL, OUTPUT);
  pinMode(LED_ROJO, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {

  // =====================================
  // LECTURA DE SENSORES REALES
  // =====================================

  float tempIzq = dhtIzq.readTemperature();
  float humedadDer = dhtDer.readHumidity();

  int rawLM35 = analogRead(LM35_PIN);
  float voltaje = rawLM35 * (5.0 / 1023.0);
  float tempLM35 = voltaje * 100.0;

  if (isnan(tempIzq) || isnan(humedadDer)) {
    Serial.println("Error leyendo DHT11");
    delay(2000);
    return;
  }

  // =====================================
  // EMULACION DE PH
  // =====================================
  // Frio = Acido
  // Normal = Neutro
  // Caliente = Basico/Contaminado

  int ph;

  if (tempIzq <= 20.0)
  {
    ph = 6;
  }
  else if (tempIzq < 22.0)
  {
    ph = 7;
  }
  else if (tempIzq < 23.5)
  {
    ph = 8;
  }
  else
  {
    ph = 9;
  }

  // =====================================
  // TURBIDEZ
  // =====================================
  // Mas humedad = mas turbidez

  int turbidez = map((int)humedadDer, 40, 80, 0, 100);
  turbidez = constrain(turbidez, 0, 100);

  // =====================================
  // HIDROCARBUROS
  // =====================================
  // Mas temperatura LM35 = mas contaminacion

  int hidrocarburos = map((int)tempLM35, 20, 35, 0, 100);
  hidrocarburos = constrain(hidrocarburos, 0, 100);

  // =====================================
  // SEMAFORO
  // =====================================

  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AZUL, LOW);
  digitalWrite(LED_ROJO, LOW);
  noTone(BUZZER_PIN);

  String estado;

  if (ph == 7)
  {
    digitalWrite(LED_VERDE, HIGH);
    estado = "OPTIMO - AGUA LIMPIA";
  }
  else if (ph == 6 || ph == 8)
  {
    digitalWrite(LED_AZUL, HIGH);
    estado = "PRECAUCION - PH ALTERADO";
  }
  else
  {
    digitalWrite(LED_ROJO, HIGH);

    // Alarma mas suave
    tone(BUZZER_PIN, 250);
    delay(50);
    noTone(BUZZER_PIN);

    estado = "ALERTA DE PELIGRO - PH CRITICO";
  }

  // =====================================
  // MONITOR SERIE
  // =====================================

  Serial.println();
  Serial.println("================================================");
  Serial.println("[ DATOS REALES DE LOS SENSORES ]");

  Serial.print("-> Temp. Sensor Izquierdo: ");
  Serial.print(tempIzq);
  Serial.println(" *C");

  Serial.print("-> Humedad Sensor Derecho: ");
  Serial.print(humedadDer);
  Serial.println(" %");

  Serial.print("-> Temp. Modulo LM35: ");
  Serial.print(tempLM35);
  Serial.print(" *C (Raw: ");
  Serial.print(rawLM35);
  Serial.println(")");

  Serial.println();

  Serial.println("[ SIMULACION / EMULACION DE AGUA ]");

  Serial.print("-> pH Calculado: ");
  Serial.println(ph);

  Serial.print("-> Turbidez Calculada: ");
  Serial.print(turbidez);
  Serial.println(" %");

  Serial.print("-> Hidrocarburos Calculados: ");
  Serial.print(hidrocarburos);
  Serial.println(" %");

  Serial.print("ESTADO GENERAL: [ ");
  Serial.print(estado);
  Serial.println(" ]");

  delay(2000);
}