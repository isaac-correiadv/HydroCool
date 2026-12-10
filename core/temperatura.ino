#include <DHT.h>

#define DHTPIN 2
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println(F("Iniciando DHT22..."));
  dht.begin();
}

void loop() {
  delay(2000); // O DHT22 precisa de ~2s entre leituras

  float umidade = dht.readHumidity();
  float temperatura = dht.readTemperature(); // °C

  if (isnan(umidade) || isnan(temperatura)) {
    Serial.println(F("Falha ao ler o sensor! Verifique as ligações."));
    return;
  }

  float sensacao = dht.computeHeatIndex(temperatura, umidade, false);

  Serial.print(F("Temperatura: "));
  Serial.print(temperatura);
  Serial.print(F(" °C | Umidade: "));
  Serial.print(umidade);
  Serial.print(F(" % | Sensação: "));
  Serial.print(sensacao);
  Serial.println(F(" °C"));
}