#include "mqtt.h"

#include <WiFi.h>
#include <PubSubClient.h>

// ============================
// CONFIGURAÇÕES THINGSPEAK
// ============================

const char* MQTT_SERVER = "mqtt3.thingspeak.com";
const int MQTT_PORT = 1883;

const char* MQTT_CLIENT_ID = "Iyw1AAs2DQYNKDUlHDMPEiE";
const char* MQTT_USERNAME = "Iyw1AAs2DQYNKDUlHDMPEiE";
const char* MQTT_PASSWORD = "Hs+C3oV9DFpd4V4/MQz000a5";

const char* MQTT_TOPIC_ATUADOR = "channels/3581994/subscribe/fields/field1";
 
String valorMQTT = "";    // variavel para enviar informação
// Declaração da função
void receberComandoMQTT(char* topic, byte* payload, unsigned int length);

// ============================
// MQTT
// ============================

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// ============================
// INICIALIZA MQTT
// ============================

void iniciarMQTT()
{
    mqttClient.setServer(MQTT_SERVER, MQTT_PORT);

    mqttClient.setCallback(receberComandoMQTT);
  
}

// ============================
// MANTEM CONEXAO MQTT
// ============================

void manterMQTT()
{
    if (!mqttClient.connected())
    {
       
        if (mqttClient.connect(
                MQTT_CLIENT_ID,
                MQTT_USERNAME,
                MQTT_PASSWORD))
        {
            
            mqttClient.subscribe(MQTT_TOPIC_ATUADOR);    
            
        }
    }

    mqttClient.loop();
}



// ============================
// RECEBE COMANDO MQTT
// ============================

void receberComandoMQTT(char* topic, byte* payload, unsigned int length)
{
   
    valorMQTT = "";

    for (unsigned int i = 0; i < length; i++)
    {
        valorMQTT += (char)payload[i];
    }
    valorMQTT.trim(); // Remove espaços ou quebras de linha invisíveis
}
String obterValorMQTT()
{
    String comandoLido = valorMQTT; // Salva o valor atual
    valorMQTT = "";                 // Limpa a variável para que não fique persistente
    return comandoLido;
}
