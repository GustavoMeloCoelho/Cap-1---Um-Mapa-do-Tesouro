#include <DHT.h>

// Mapeamento dos pinos do ESP32
#define DHT_PIN 15       // Pino de dados do sensor de umidade
#define LDR_PIN 34       // Pino do sensor de luz (pH)
#define RELAY_PIN 26     // Pino que aciona o relé (bomba)
#define BTN_N_PIN 27     // Pino do botão Nitrogênio
#define BTN_P_PIN 14     // Pino do botão Fósforo
#define BTN_K_PIN 12     // Pino do botão Potássio

// Configuração do sensor DHT
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  // Inicia a comunicação serial para vermos os dados no monitor
  Serial.begin(115200);

  // Configura os pinos dos botões como entrada com resistor pull-up
  pinMode(BTN_N_PIN, INPUT_PULLUP);
  pinMode(BTN_P_PIN, INPUT_PULLUP);
  pinMode(BTN_K_PIN, INPUT_PULLUP);

  // Configura o pino do relé como saída
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW); // Garante que a bomba começa desligada

  // Inicia o sensor DHT
  dht.begin();
}

void loop() {
  // --- Leitura dos Sensores ---
  float umidade = dht.readHumidity();
  
  // --- CORREÇÃO DEFINITIVA AQUI ---
  // Lemos o valor já como um float para garantir o cálculo decimal
  float ldr_valor = analogRead(LDR_PIN); 
  
  // Mapeia o valor do LDR
  float ph = (ldr_valor / 4095.0) * 14.0;

  // Leitura dos botões (pressionado = LOW por causa do PULLUP)
  bool n_presente = digitalRead(BTN_N_PIN) == LOW;
  bool p_presente = digitalRead(BTN_P_PIN) == LOW;
  bool k_presente = digitalRead(BTN_K_PIN) == LOW;
  
  // Exibe os valores lidos no Monitor Serial
  Serial.print("Umidade do Solo: ");
  Serial.print(umidade);
  Serial.print("% | pH Simulado: ");
  Serial.print(ph, 2); // Força a exibição de 2 casas decimais
  Serial.print(" | NPK: ");
  Serial.print(n_presente ? "N " : "");
  Serial.print(p_presente ? "P " : "");
  Serial.println(k_presente ? "K" : "");

  // --- LÓGICA DE DECISÃO BÁSICA ---
  // Ligar irrigação se a umidade for menor que 60% E o pH estiver entre 6 e 7
  if (umidade < 60.0 && ph > 6.0 && ph < 7.0) {
    digitalWrite(RELAY_PIN, HIGH); // Liga o relé (bomba)
    Serial.println("STATUS: IRRIGANDO...");
  } else {
    digitalWrite(RELAY_PIN, LOW);  // Desliga o relé (bomba)
    Serial.println("STATUS: Irrigação desnecessária.");
  }
  
  // Espera 2 segundos antes da próxima leitura
  delay(2000);
}