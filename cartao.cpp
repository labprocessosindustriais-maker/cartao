#include "cartao.h"
#include <SPI.h>
#include "planilha.h"  
#include <MFRC522.h>

#define SS_PIN  5
#define RST_PIN 22

MFRC522 rfid(SS_PIN, RST_PIN);

// Estrutura do Aluno
struct Aluno {
    String uid;
    String nome;
    String matricula;
    bool ativo;
};

#define MAX_ALUNOS 20
Aluno bancoAlunos[MAX_ALUNOS];
int totalAlunos = 0;

// ==========================================
// VARIÁVEIS DE CONTROLE DE ESTADO (MÁQUINAS)
// ==========================================
bool aguardandoCadastro = false;
String uidPendente = "";

void initRFID() {
    SPI.begin();       
    rfid.PCD_Init();
}

bool lerCartaoRFID(String &uidString) {
    if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
        return false;
    }

    uidString = "";
    for (byte i = 0; i < rfid.uid.size; i++) {
        uidString += (rfid.uid.uidByte[i] < 0x10 ? "0" : "");
        uidString += String(rfid.uid.uidByte[i], HEX);
    }
    uidString.toUpperCase();

    rfid.PICC_HaltA();       
    rfid.PCD_StopCrypto1();  
    
    return true;
}

// Retorna se o sistema está esperando o MQTT mandar os dados do cartão
bool estaAguardandoCadastro() {
    return aguardandoCadastro;
}

String obterUIDPendente() {
    return uidPendente;
}

// Ativa o modo de espera para um UID recém-lido
void iniciarEsperaCadastro(String uid) {
    uidPendente = uid;
    aguardandoCadastro = true;
    Serial.println("--------------------------------------------------");
    Serial.print("Cartão novo detectado (UID: ");
    Serial.print(uid);
    Serial.println(").");
    Serial.println("Aguardando Nome e Matrícula via MQTT para cadastrar...");
    Serial.println("--------------------------------------------------");
}

// Conclui o cadastro usando o nome e matrícula que chegaram via MQTT
void concluirCadastroPendente(String nome, String matricula) {
    if (!aguardandoCadastro) return;

    nome.trim();
    matricula.trim();

    // Salva no banco de alunos (memória do ESP32)
    if (totalAlunos < MAX_ALUNOS) {
        bancoAlunos[totalAlunos] = {uidPendente, nome, matricula, true};
        totalAlunos++;

        Serial.println("--- CADASTRO FINALIZADO COM SUCESSO! ---");
        Serial.print("UID: "); Serial.println(uidPendente);
        Serial.print("Nome: "); Serial.println(nome);
        Serial.print("Matrícula: "); Serial.println(matricula);
        Serial.println("------------------------------------------");

        // Envia também para o Google Sheets / Drive
        if (enviarParaPlanilha(uidPendente, nome, matricula)) {
            Serial.println("[PLANILHA] Cadastro enviado para o Google Drive!");
        } else {
            Serial.println("[PLANILHA] Falha ao enviar (o cadastro continua salvo no ESP32).");
        }
    } else {
        Serial.println("Erro: Banco de alunos cheio!");
    }

    // Reseta o estado de espera
    aguardandoCadastro = false;
    uidPendente = "";
}

// ==========================================
// BUSCAR ALUNO PELO UID (Uso normal)
// ==========================================
bool buscarAlunoPorUID(String uid, String &nomeRetorno, String &matriculaRetorno) {
    uid.toUpperCase();
    uid.trim();

    for (int i = 0; i < totalAlunos; i++) {
        if (bancoAlunos[i].ativo && bancoAlunos[i].uid == uid) {
            nomeRetorno = bancoAlunos[i].nome;
            matriculaRetorno = bancoAlunos[i].matricula;
            return true; 
        }
    }
    return false; 
}
