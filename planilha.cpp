#include "planilha.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// Cole aqui a URL que termina em /exec (a do "App da Web")
static const char* SCRIPT_URL = "https://script.google.com/macros/s/AKfycbzqZOMM3wl5doXEw7ytjdRsZ0qwDzV-s2ezyQhgkMCqW_Li1AvR02mYILKuLD-4lkWPjA/exec";

// Tem que ser IGUAL ao TOKEN que você colocou no Apps Script
static const char* SCRIPT_TOKEN = "senha123";

// Escapa aspas e barras para não quebrar o JSON
static String escaparJson(String texto) {
    texto.replace("\\", "\\\\");
    texto.replace("\"", "\\\"");
    texto.replace("\n", " ");
    texto.replace("\r", " ");
    return texto;
}

bool enviarParaPlanilha(const String &uid, const String &nome, const String &matricula) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[PLANILHA] Sem Wi-Fi, não foi possível enviar.");
        return false;
    }

    String json = "{";
    json += "\"token\":\""     + escaparJson(SCRIPT_TOKEN) + "\",";
    json += "\"uid\":\""       + escaparJson(uid)          + "\",";
    json += "\"nome\":\""      + escaparJson(nome)         + "\",";
    json += "\"matricula\":\"" + escaparJson(matricula)    + "\"";
    json += "}";

    // ---------- 1) POST (o Google recebe e grava a linha) ----------
    String destino = "";
    {
        WiFiClientSecure client;
        client.setInsecure();

        HTTPClient http;
        http.begin(client, SCRIPT_URL);
        http.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);  // NÃO seguir sozinho
        http.setTimeout(15000);
        http.addHeader("Content-Type", "application/json");

        const char* cabecalhos[] = {"Location"};
        http.collectHeaders(cabecalhos, 1);

        int codigo = http.POST(json);
        Serial.printf("[PLANILHA] POST -> HTTP %d\n", codigo);

        if (codigo == 301 || codigo == 302 || codigo == 303) {
            destino = http.header("Location");
        } else if (codigo == 200) {
            String resp = http.getString();
            http.end();
            return resp == "OK";
        }
        http.end();

        if (destino == "") {
            Serial.println("[PLANILHA] Sem redirecionamento, falha no envio.");
            return false;
        }
    }

    // ---------- 2) GET na URL de resposta (lê o "OK") ----------
    WiFiClientSecure client2;
    client2.setInsecure();

    HTTPClient http2;
    http2.begin(client2, destino);
    http2.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);
    http2.setTimeout(15000);

    int codigo2 = http2.GET();
    String resposta = http2.getString();
    http2.end();

    Serial.printf("[PLANILHA] GET -> HTTP %d - %s\n", codigo2, resposta.c_str());

    return (codigo2 == 200 && resposta == "OK");
}

int buscarNaPlanilha(const String &uid, String &nome, String &matricula) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[PLANILHA] Sem Wi-Fi, não foi possível consultar.");
        return -1;
    }

    String url = String(SCRIPT_URL) + "?token=" + SCRIPT_TOKEN + "&uid=" + uid;

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    http.begin(client, url);
    http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);  // em GET, seguir o redirect funciona
    http.setTimeout(15000);

    int codigo = http.GET();
    String resposta = http.getString();
    http.end();
    resposta.trim();

    Serial.printf("[PLANILHA] Consulta -> HTTP %d - %s\n", codigo, resposta.c_str());

    if (codigo != 200) return -1;
    if (resposta == "NAO_ENCONTRADO") return 0;

    if (resposta.startsWith("OK;")) {
        String resto = resposta.substring(3);
        int p = resto.indexOf(';');
        if (p < 0) return -1;
        nome = resto.substring(0, p);
        matricula = resto.substring(p + 1);
        return 1;
    }

    return -1;  // "Token invalido", "UID vazio", etc.
}

