// Copyright 2026 Davi Lopes Brito

#include <gtest/gtest.h>
#include "./monitora_logs.hpp"

// Teste R1: Arquivo não existe
TEST(MonitorLogsTest, RetornaVazioSeIndiceNaoExistir) {
    std::vector<std::string> resultado = ler_indice_logs("arquivo_inexistente.txt");
    EXPECT_TRUE(resultado.empty());
}

TEST(MonitorLogsTest, LeCaminhosDoArquivoComSucesso) {
    std::vector<std::string> resultado = ler_indice_logs("Logs/logs.txt");
    EXPECT_FALSE(resultado.empty());
    EXPECT_EQ(resultado.size(), 2); // teste funciona se atualizado a quantidade de logs no arquivo logs.txt
}