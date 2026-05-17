// Copyright 2026 Davi Lopes Brito

#include <string>
#include <vector>
#include <fstream>
#include <iostream>

std::vector<std::string> ler_indice_logs(const std::string& nomeArquivo) {
    std::vector<std::string> caminhosLogs;

    if (nomeArquivo.empty()) {
        return caminhosLogs;
    }

    std::ifstream arquivo(nomeArquivo);

    if (!arquivo.is_open()) { // Arquivo não encontrado
        return caminhosLogs;
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (!linha.empty()) {
            caminhosLogs.push_back(linha);
        }
    }

    arquivo.close();
    return caminhosLogs;
}
