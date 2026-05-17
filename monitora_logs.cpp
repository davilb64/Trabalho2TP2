// Copyright 2026 Davi Lopes Brito

#include "./monitora_logs.hpp"
#include <fstream>
#include <string>
#include <vector>

// func. auxiliar para as outras
static std::vector<std::string> ler_linhas_arquivo(const std::string& caminho) {
    std::vector<std::string> linhas;

    if (caminho.empty()) {
        return linhas;
    }

    std::ifstream arquivo(caminho);

    if (!arquivo.is_open()) {
        return linhas;
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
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
    return ler_linhas_arquivo(nome_log);
}

bool validar_formato_linha(const std::string& linha) {
    return true;
}