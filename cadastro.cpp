#include "cadastro.h"
#include "cartao.h"
#include "planilha.h"

// Estados internos do processo de cadastro
// 0 = Ocioso (modo leitura normal)
// 1 = Comando "cadastro" recebido via MQTT, aguardando aproximar o cartão físico
// 2 = Cartão aproximado, aguardando receber "NOME;MATRICULA" via MQTT
static int estadoProcessoCadastro = 0;
static String uidEmCadastro = "";

void processarSistemaRFID(String valorMQTT) {
    valorMQTT.trim();

    // 1. SE RECEBEU COMANDO VIA MQTT
    if (valorMQTT != "") {
        // Se o comando for "cadastro"
        if (valorMQTT.equalsIgnoreCase("cadastro")) {
            estadoProcessoCadastro = 1;
            Serial.println("\n[SISTEMA] Comando de cadastro iniciado via MQTT!");
            Serial.println("[SISTEMA] Por favor, APROXIME O CARTÃO do leitor...");
            return;
        }

        // Se o sistema está no Passo 2 (aguardando NOME;MATRICULA via MQTT)
        if (estadoProcessoCadastro == 2) {
            int pontoVirgula = valorMQTT.indexOf(';');
            if (pontoVirgula != -1) {
                String nome = valorMQTT.substring(0, pontoVirgula);
                String matricula = valorMQTT.substring(pontoVirgula + 1);

                // Conclui o cadastro usando as funções do cartao.cpp
                iniciarEsperaCadastro(uidEmCadastro);
                concluirCadastroPendente(nome, matricula);

                // Reseta o processo para o estado normal
                estadoProcessoCadastro = 0;
                uidEmCadastro = "";
            } else {
                Serial.println("[ERRO] Formato inválido! Envie via MQTT no formato: NOME;MATRICULA");
            }
            return;
        }
    }

    // 2. LEITURA FÍSICA DO CARTÃO RFID
    String uidCartao = "";
    if (lerCartaoRFID(uidCartao)) {

        // FLUXO DE CADASTRO - PASSO 1: usuário digitou "cadastro" e encostou o cartão
        if (estadoProcessoCadastro == 1) {

            // Verifica se o cartão já está na planilha
            String nomeEx = "", matEx = "";
            if (buscarNaPlanilha(uidCartao, nomeEx, matEx) == 1) {
                Serial.println("[SISTEMA] Este cartão JÁ está cadastrado na planilha!");
                Serial.print("Nome: "); Serial.println(nomeEx);
                Serial.print("Matrícula: "); Serial.println(matEx);
                estadoProcessoCadastro = 0;
                return;
            }

            uidEmCadastro = uidCartao;
            estadoProcessoCadastro = 2; // Avança para esperar nome e matrícula

            Serial.print("\n[SISTEMA] Cartão capturado (UID: ");
            Serial.print(uidEmCadastro);
            Serial.println(").");
            Serial.println("[SISTEMA] Agora envie o Nome e a Matrícula via MQTT no formato: NOME;MATRICULA");
            return;
        }

        // Se encostou o mesmo cartão que está pendente de cadastro
        if (estaAguardandoCadastro() && obterUIDPendente() == uidCartao) {
            Serial.println("Este cartão já está aguardando o envio do nome e matrícula via MQTT!");
            return;
        }

        // LEITURA NORMAL DE ACESSO (consulta a planilha)
        String nomeAluno = "";
        String matriculaAluno = "";

        int resultado = buscarNaPlanilha(uidCartao, nomeAluno, matriculaAluno);

        if (resultado == 1) {
            Serial.println("--------------------------------");
            Serial.println("Acesso Permitido!");
            Serial.print("Nome: "); Serial.println(nomeAluno);
            Serial.print("Matrícula: "); Serial.println(matriculaAluno);
            Serial.println("--------------------------------");
        } else if (resultado == 0) {
            Serial.println("Acesso Negado: Cartão não cadastrado! (Envie 'cadastro' via MQTT para registrá-lo)");
        } else {
            Serial.println("[ERRO] Não foi possível consultar a planilha. Tente novamente.");
        }
    }
}
