// Copyright 2026 Davi Lopes Brito

#include "./monitora_logs.hpp"
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> ler_indice_logs(const std::string& nome_arquivo) {
    std::vector<std::string> caminhos_logs;

    if (nome_arquivo.empty()) {
        return caminhos_logs;
    }

    std::ifstream arquivo(nome_arquivo);

    if (!arquivo.is_open()) {
        return caminhos_logs;
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (!linha.empty()) {
            caminhos_logs.push_back(linha);
        }
    }

    return caminhos_logs;
}

std::vector<std::string> ler_log(const std::string& nome_log) {
    std::vector<std::string> log_transcrito;

    if (nome_log.empty()) {
        return log_transcrito;
    }

    std::ifstream log(nome_log);

    if (!log.is_open()) {
        return log_transcrito;
    }

    std::string linha;
    while (std::getline(log, linha)) {
        if (!linha.empty()) {
            log_transcrito.push_back(linha);
        }
    }

    return log_transcrito;
}
