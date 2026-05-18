// Copyright 2026 Davi Lopes Brito

#include "./monitora_logs.hpp"
#include <fstream>
#include <regex>  // NOLINT(build/c++11)
#include <string>
#include <vector>

static const char kLogRegexPattern[] =
    R"(^([0-2]?[0-9]|3[01])/([0]?[1-9]|1[0-2])/([0-9]{4})\s+([01]?[0-9]|2[0-3]):([0-5][0-9]):([0-5][0-9])\s+(.{1,100})$)";

// Função auxiliar para as demais
static std::vector<std::string> ler_linhas_arquivo(const std::string& caminho) {
    std::vector<std::string> linhas;

    if (caminho.empty()) {  // Assertiva de entrada
        return linhas;
    }

    std::ifstream arquivo(caminho);
    if (!arquivo.is_open()) {
        return linhas;
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (!linha.empty() && linha.back() == '\r') {
            linha.pop_back();
        }

        if (!linha.empty()) {
            linhas.push_back(linha);
        }
    }

    return linhas;
}

// Função auxiliar estática que une as validações (Regex + Data + Hora)
static bool linha_valida_completa(const std::string& linha) {
    if (linha.empty()) {
        return false;
    }

    static const std::regex padrao(kLogRegexPattern);
    std::smatch matches;

    if (!std::regex_match(linha, matches, padrao)) {
        return false;
    }

    int dia = std::stoi(matches[1].str());
    int mes = std::stoi(matches[2].str());
    int ano = std::stoi(matches[3].str());

    int hora = std::stoi(matches[4].str());
    int minuto = std::stoi(matches[5].str());
    int segundo = std::stoi(matches[6].str());

    std::string string_info = matches[7].str();

    if (!validar_data(dia, mes, ano)) {
        return false;
    }

    if (!validar_hora(hora, minuto, segundo)) {
        return false;
    }

    if (!valida_string_info(string_info)) {
        return false;
    }

    return true;
}

std::vector<std::string> ler_indice_logs(const std::string& nome_arquivo) {
    return ler_linhas_arquivo(nome_arquivo);
}

std::vector<std::string> ler_log(const std::string& nome_log) {
    const std::vector<std::string> linhas_cruas = ler_linhas_arquivo(nome_log);
    std::vector<std::string> linhas_validas;

    linhas_validas.reserve(linhas_cruas.size());

    for (const std::string& linha : linhas_cruas) {
        if (linha_valida_completa(linha)) {
            linhas_validas.push_back(linha);
        }
    }

    return linhas_validas;
}

bool validar_formato_linha(const std::string& linha) {
    if (linha.empty()) {  // Assertiva de entrada
        return false;
    }

    static const std::regex padrao(kLogRegexPattern);
    return std::regex_match(linha, padrao);
}

bool validar_data(int dia, int mes, int ano) {
    if (ano <= 0) {  // Assertiva de entrada
        return false;
    }

    if (mes < 1 || mes > 12 || dia < 1 || dia > 31) {
        return false;
    }

    // Vetor com os dias máximos de cada mês
    static const int dias_por_mes[] =
        {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int limite_dias = dias_por_mes[mes];

    // bissexto
    if (mes == 2) {
        bool bissexto = (ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0);
        if (bissexto) {
            limite_dias = 29;
        }
    }

    return dia <= limite_dias;
}

bool validar_hora(int hora, int minuto, int segundo) {
    if (segundo < 0 || minuto < 0 || hora < 0) {  // Assertiva de entrada
        return false;
    }

    return (hora <= 23 && minuto <= 59 && segundo <= 59);
}

bool valida_string_info(const std::string& string_info) {
    if (string_info.empty()) {  // Assertiva de entrada
        return false;
    }

    return string_info.length() <= 100;
}

bool arquivo_existe(const std::string& caminho) {
    if (caminho.empty()) {  // Assertiva de entrada
        return false;
    }

    std::ifstream arquivo(caminho);
    return arquivo.is_open();
}

void criar_destino_se_nao_existir(const std::string& caminho) {
    if (caminho.empty()) {  // Assertiva de entrada
        return;
    }

    if (!arquivo_existe(caminho)) {
        std::ofstream{caminho};
    }
}

bool veio_antes(const std::string& linha1, const std::string& linha2) {
    if (linha1.empty() || linha2.empty()) {  // Assertiva de entrada
        return false;
    }

    static const std::regex padrao(kLogRegexPattern);
    std::smatch matches1, matches2;

    if (!std::regex_match(linha1, matches1, padrao) ||
        !std::regex_match(linha2, matches2, padrao)) {
        return false;
    }

    int dia1 = std::stoi(matches1[1].str());
    int mes1 = std::stoi(matches1[2].str());
    int ano1 = std::stoi(matches1[3].str());
    int hora1 = std::stoi(matches1[4].str());
    int min1 = std::stoi(matches1[5].str());
    int seg1 = std::stoi(matches1[6].str());

    int dia2 = std::stoi(matches2[1].str());
    int mes2 = std::stoi(matches2[2].str());
    int ano2 = std::stoi(matches2[3].str());
    int hora2 = std::stoi(matches2[4].str());
    int min2 = std::stoi(matches2[5].str());
    int seg2 = std::stoi(matches2[6].str());

    if (ano1 != ano2) return ano1 < ano2;
    if (mes1 != mes2) return mes1 < mes2;
    if (dia1 != dia2) return dia1 < dia2;
    if (hora1 != hora2) return hora1 < hora2;
    if (min1 != min2) return min1 < min2;

    return seg1 < seg2;
}

void inserir_linha_ordenada(const std::string& caminho_destino,
    const std::string& nova_linha) {
    if (caminho_destino.empty() ||
        nova_linha.empty()) {  // Assertiva de entrada
        return;
    }

    // carrega o cache
    std::vector<std::string> cache = ler_linhas_arquivo(caminho_destino);

    if (cache.empty() || veio_antes(nova_linha, cache[0])) {
        cache.insert(cache.begin(), nova_linha);  // insere no inicio
    } else {
        cache.push_back(nova_linha);
    }

    // salva o cache de volta
    std::ofstream arquivo(caminho_destino);
    if (arquivo.is_open()) {
        for (const std::string& linha : cache) {
            arquivo << linha << "\n";
        }
    }
}
