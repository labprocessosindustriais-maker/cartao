#include <Arduino.h>
#include "selecionarWifi.h"
#include "mqtt.h"
#include <MFRC522.h>
#include "cartao.h"
#include "cadastro.h"

void setup() {
  selecionar_wifi();
  Serial.begin(115200);
  
  initRFID();
  iniciarMQTT();
  
  Serial.println("Sistema iniciado. Aproxime um cartão ou envie 'cadastro' via MQTT...");
}

void loop() {
  // Mantém a conexão MQTT ativa
  manterMQTT();
  
  // Pega a mensagem MQTT que chegou
  String valorMQTT = obterValorMQTT();

  // Processa toda a inteligência (Cadastro via MQTT + Leitura e Acesso de Cartões)
  processarSistemaRFID(valorMQTT);
}
