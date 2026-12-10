    #include "selecionarWifi.h"
    #include <WiFi.h>


    const char* SSID2 = "substituir";
    const char* SENHA2 = "substituir";

    const char* SSID1 = "substituir";
    const char* SENHA1 = "substituir";

    void selecionar_wifi()
    {
        Serial.println("Tentando conectar na rede 1...");

        WiFi.begin(SSID1, SENHA1);

        unsigned long inicio = millis();

        while (WiFi.status() != WL_CONNECTED &&
            millis() - inicio < 10000)
        {
            delay(500);
            Serial.print(".");
        }

        if (WiFi.status() == WL_CONNECTED)
        {
            Serial.println();
            Serial.println("Conectado na rede 1!");
            Serial.print("IP: ");
            Serial.println(WiFi.localIP());
            return;
        }

        Serial.println();
        Serial.println("Rede 1 nao disponivel.");

        WiFi.disconnect();
        delay(500);

        Serial.println("Tentando conectar na rede 2...");

        WiFi.begin(SSID2, SENHA2);

        inicio = millis();

        while (WiFi.status() != WL_CONNECTED &&
            millis() - inicio < 10000)
        {
            delay(500);
            Serial.print(".");
        }

        if (WiFi.status() == WL_CONNECTED)
        {
            Serial.println();
            Serial.println("Conectado na rede 2!");
            Serial.print("IP: ");
            Serial.println(WiFi.localIP());
            return;
        }

        Serial.println();
        Serial.println("Nenhuma rede disponivel.");
    }

