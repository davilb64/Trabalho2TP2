// Copyright 2026 Davi Lopes Brito

#include "./monitora_logs.hpp"
#include <fstream>
#include <regex>  // NOLINT(build/c++11)
#include <string>
#include <vector>

// Funçao auxiliar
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

std::vector<std::string> ler_indice_logs(const std::string& nome_arquivo) {
    return ler_linhas_arquivo(nome_arquivo);
}

std::vector<std::string> ler_log(const std::string& nome_log) {
    const std::vector<std::string> linhas_cruas = ler_linhas_arquivo(nome_log);
    std::vector<std::string> linhas_validas;

    // reserva espaco em memoria
    linhas_validas.reserve(linhas_cruas.size());

    for (const std::string& linha : linhas_cruas) {
        if (validar_formato_linha(linha)) {
            linhas_validas.push_back(linha);
        }
    }

    return linhas_validas;
}

bool validar_formato_linha(const std::string& linha) {
    if (linha.empty()) {  // Assertiva de entrada
        return false;
    }

    static const std::regex padrao(
        R"(^([0-2]?[0-9]|3[01])/([0]?[1-9]|1[0-2])/([0-9]{4})\s+([01]?[0-9]|2[0-3]):([0-5][0-9]):([0-5][0-9])\s+(.{1,100})$)");

    return std::regex_match(linha, padrao);
}

bool validar_data(int dia, int mes, int ano) {
    if (ano <= 0) {  // assertiva de entrada
        return false;
    }

    if (dia <= 0 || dia > 31 || mes <= 0 || mes > 12) {
        return false;
    }

    if ((mes == 4 || mes == 6 || mes == 8 || mes == 11)
        && dia == 31) {
        return false;
    }

    if ((mes == 2) && dia > 29) {
        return false;
    }

    return true;
}
