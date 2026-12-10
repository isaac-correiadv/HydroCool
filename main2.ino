#include <DHT.h>

const int MOTORES[] = {8, 9, 10};
const int NUM_MOTORES = 3;
const int PINO_NEVOA = 6;       // ligado em paralelo com o botão da placa
const int PINO_TRIG = 13;
const int PINO_ECHO = 12;
const int PINO_DHT = 3;

const float TEMP_QUENTE = 28.0;     // °C: a partir daqui liga a névoa
const int MARGEM_CM = 30;           // queda de distância para detectar pessoa
const int LEITURAS_CONFIRMA = 3;    // leituras seguidas para confirmar presença
const unsigned long TEMPO_LIGADO = 5UL * 60UL * 1000UL;   // ciclo do ventilador

// ===== AJUSTE COM OS TESTES NA BANCADA =====
const unsigned long TEMPO_NEVOA = 5UL * 60UL * 1000UL;    // X minutos do timer da placa
const int CLIQUES_PARA_LIGAR = 1;      // cliques até chegar na velocidade desejada
const int CLIQUES_PARA_DESLIGAR = 0;   // cliques extras para desligar (0 = não cancela,
                                       // deixa o timer da placa desligar sozinho)
const int TEMPO_APERTO_MS = 150;       // duração de cada aperto
const int PAUSA_ENTRE_CLIQUES_MS = 250;
// ===========================================

enum Estado { NADA, VENTILADOR, VENTILADOR_NEVOA };

DHT dht(PINO_DHT, DHT11);

long distanciaNormal = 0;
int  contagemPresenca = 0;
unsigned long inicio = 0;
bool ciclo = false;                 // true = dentro dos 5 minutos
float temp = NAN;
unsigned long ultimaTemp = 0;
unsigned long ultimoLoop = 0;

// Estado da névoa (a placa liga com clique e desliga sozinha pelo timer)
unsigned long ultimoClique = 0;
bool nevoaAtiva = false;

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

// Botão ativo em LOW: aperta puxando para GND, solta deixando o pino flutuar
void clicarBotao() {
  digitalWrite(PINO_NEVOA, LOW);
  pinMode(PINO_NEVOA, OUTPUT);   // aperta
  delay(TEMPO_APERTO_MS);
  pinMode(PINO_NEVOA, INPUT);    // solta
}

void clicarVezes(int n) {
  for (int i = 0; i < n; i++) {
    clicarBotao();
    delay(PAUSA_ENTRE_CLIQUES_MS);
  }
}

void aplicarEstado(Estado e) {
  bool motor = (e != NADA);
  bool querNevoa = (e == VENTILADOR_NEVOA);

  for (int i = 0; i < NUM_MOTORES; i++) digitalWrite(MOTORES[i], motor);

  // O timer da placa terminou sozinho
  if (nevoaAtiva && millis() - ultimoClique >= TEMPO_NEVOA) {
    nevoaAtiva = false;
  }

  // Quer névoa e ela está parada: clica para ligar
  if (querNevoa && !nevoaAtiva) {
    clicarVezes(CLIQUES_PARA_LIGAR);
    ultimoClique = millis();
    nevoaAtiva = true;
  }

  // Não quer mais névoa e ela ainda está rodando: cancela (se configurado)
  if (!querNevoa && nevoaAtiva && CLIQUES_PARA_DESLIGAR > 0) {
    clicarVezes(CLIQUES_PARA_DESLIGAR);
    nevoaAtiva = false;
  }
}

void setup() {
  for (int i = 0; i < NUM_MOTORES; i++) pinMode(MOTORES[i], OUTPUT);
  pinMode(PINO_NEVOA, INPUT);    // botão solto (nunca dar HIGH nesse pino)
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

// Soldado