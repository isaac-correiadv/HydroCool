#include <DHT.h>

const int MOTORES[] = {8, 9, 10};
const int NUM_MOTORES = 3;
const int PINO_NEVOA = 6;
const int PINO_TRIG = 13;
const int PINO_ECHO = 12;
const int PINO_DHT = 3;

const float TEMP_QUENTE = 28.0;     // °C: a partir daqui liga a névoa
const int MARGEM_CM = 30;       // queda de distância para detectar pessoa
const int LEITURAS_CONFIRMA = 3;  // leituras seguidas para confirmar presença
const unsigned long TEMPO_LIGADO = 5UL * 60UL * 1000UL;

enum Estado { NADA, VENTILADOR, VENTILADOR_NEVOA };

DHT dht(PINO_DHT, DHT11);

long distanciaNormal = 0;
int  contagemPresenca = 0;
unsigned long inicio = 0;
bool ciclo = false;                 // true = dentro dos 5 minutos
float temp = NAN;
unsigned long ultimaTemp = 0;
unsigned long ultimoLoop = 0;

long lerDistanciaCm() {
  digitalWrite(PINO_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PINO_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PINO_TRIG, LOW);
  long duracao = pulseIn(PINO_ECHO, HIGH, 30000);
  if (duracao == 0) return 400;
  return duracao * 0.034 / 2;
}

void aplicarEstado(Estado e) {
  bool motor = (e != NADA);
  bool nevoa = (e == VENTILADOR_NEVOA);
  for (int i = 0; i < NUM_MOTORES; i++) digitalWrite(MOTORES[i], motor);
  digitalWrite(PINO_NEVOA, nevoa);
}

void setup() {
  for (int i = 0; i < NUM_MOTORES; i++) pinMode(MOTORES[i], OUTPUT);
  pinMode(PINO_NEVOA, OUTPUT);
  pinMode(PINO_TRIG, OUTPUT);
  pinMode(PINO_ECHO, INPUT);
  dht.begin();
  aplicarEstado(NADA);

  // Calibração com a parada vazia
  long soma = 0;
  for (int i = 0; i < 10; i++) {
    soma += lerDistanciaCm();
    delay(200);
  }
  distanciaNormal = soma / 10;
}

void loop() {
  if (millis() - ultimoLoop < 200) return;
  ultimoLoop = millis();

  // Sensores sempre lendo
  long dist = lerDistanciaCm();

  if (millis() - ultimaTemp >= 2000) {
    float t = dht.readTemperature();
    if (!isnan(t)) temp = t;
    ultimaTemp = millis();
  }

  // Presença confirmada por leituras seguidas
  if (dist < distanciaNormal - MARGEM_CM) contagemPresenca++;
  else contagemPresenca = 0;

  if (contagemPresenca >= LEITURAS_CONFIRMA) {
    inicio = millis();              // liga ou renova os 5 minutos
    ciclo = true;
  }
  if (ciclo && (millis() - inicio >= TEMPO_LIGADO)) ciclo = false;

  // Decide o estado
  bool quente = !isnan(temp) && temp >= TEMP_QUENTE;
  Estado estado;
  if (!ciclo)       estado = NADA;
  else if (quente)  estado = VENTILADOR_NEVOA;
  else              estado = VENTILADOR;

  aplicarEstado(estado);
}