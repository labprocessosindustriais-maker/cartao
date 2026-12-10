#pragma once
#include <Arduino.h>

// Envia um cadastro para a planilha do Google. Retorna true se deu certo.
bool enviarParaPlanilha(const String &uid, const String &nome, const String &matricula);

// Retorna: 1 = encontrado, 0 = não cadastrado, -1 = erro (sem Wi-Fi, token errado, etc.)
int buscarNaPlanilha(const String &uid, String &nome, String &matricula);
