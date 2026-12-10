#pragma once

#include <Arduino.h>

void iniciarMQTT();
void manterMQTT();
String obterValorMQTT();


void receberComandoMQTT(char* topic, byte* payload, unsigned int length);
