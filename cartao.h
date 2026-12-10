#pragma once
#include <Arduino.h>


void initRFID();
bool lerCartaoRFID(String &uidString);

// Funções de controle de cadastro pendente
bool estaAguardandoCadastro();
String obterUIDPendente();
void iniciarEsperaCadastro(String uid);
void concluirCadastroPendente(String nome, String matricula);

// Função para buscar o aluno na hora da leitura normal
bool buscarAlunoPorUID(String uid, String &nomeRetorno, String &matriculaRetorno);
