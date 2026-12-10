const int pinoAtomizador = 10; // Pino conectado ao sinal (SIG) do módulo

void setup() {
  pinMode(pinoAtomizador, OUTPUT); // Define o pino como saída
}

void loop() {
  digitalWrite(pinoAtomizador, HIGH); // Simula pressionar o botao
  delay(1000);                        // 
  digitalWrite(pinoAtomizador, LOW);  // solta o botao
  delay(1000);
  digitalWrite(pinoAtomizador, HIGH); // vai pro nivel 2
  delay(1000);                        // 
  digitalWrite(pinoAtomizador, LOW); 

  delay(30000);                        // Mantém ligada por 30 segundos

  digitalWrite(pinoAtomizador, HIGH); // nivel 3
  delay(1000);                        // 
  digitalWrite(pinoAtomizador, LOW);  // 
  delay(1000);
  digitalWrite(pinoAtomizador, HIGH); // desliga
  delay(1000);                        // 
  digitalWrite(pinoAtomizador, LOW);
}