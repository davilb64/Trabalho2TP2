// Copyright 2026 Davi Lopes Brito

#include <gtest/gtest.h>
#include <fstream>
#include "./monitora_logs.hpp"

// Teste R1: Arquivo logs.txt não existe
TEST(MonitorLogsTest, RetornaVazioSeIndiceNaoExistir) {
    std::vector<std::string> resultado =
        ler_indice_logs("arquivo_inexistente.txt");
    EXPECT_TRUE(resultado.empty());
}

// Teste R1: Arquivo logs.txt lido com sucesso
TEST(MonitorLogsTest, LeCaminhosDoArquivoComSucesso) {
    std::vector<std::string> resultado = ler_indice_logs("Logs/logs.txt");
    EXPECT_FALSE(resultado.empty());
    EXPECT_EQ(resultado.size(), 6);  // qtd logs
}


// Teste R2: Arquivo de log referenciado não existe
TEST(MonitorLogsTest, RetornaVazioSeLogNaoExistir) {
    std::vector<std::string> log_transcrito =
        ler_log("Logs/arquivo_inexistente.txt");
    EXPECT_TRUE(log_transcrito.empty());
}

// Teste R3: Arquivo de log referenciado aberto
TEST(MonitorLogsTest, LeLinhasDoLogComSucesso) {
    std::vector<std::string> log_transcrito =
        ler_log("Logs/pastaLogs1/log1.txt");
    EXPECT_FALSE(log_transcrito.empty());
}

// Teste R4: Linha com formato Regex incorreto
TEST(MonitorLogsTest, RejeitaLinhaForaDoPadraoRegex) {
    bool valido1 =
        validar_formato_linha("16/1/202613:27Log_colado");
    EXPECT_FALSE(valido1);

    bool valido2 =
        validar_formato_linha("Isso aqui e uma receita de bolo");
    EXPECT_FALSE(valido2);
}

// Teste R4: Ler log deve ignorar linhas com regex quebrado
TEST(MonitorLogsTest, LerLogIgnoraLinhasForaDoPadrao) {
    std::vector<std::string> resultado =
        ler_log("Logs/pastaLogs1/log_sujo.txt");
    EXPECT_EQ(resultado.size(), 1);
}

// Teste R5: Valida datas
TEST(MonitorLogsTest, RejeitaDatasLogicamenteInvalidas) {
    EXPECT_FALSE(validar_data(32, 1, 2026));

    EXPECT_FALSE(validar_data(31, 4, 2026));

    EXPECT_FALSE(validar_data(30, 2, 2026));

    EXPECT_FALSE(validar_data(15, 13, 2026));
}

TEST(MonitorLogsTest, AceitaDatasLogicamenteValidas) {
    EXPECT_TRUE(validar_data(31, 1, 2026));
    EXPECT_TRUE(validar_data(30, 4, 2026));
    EXPECT_TRUE(validar_data(28, 2, 2026));
}

// Teste R6: Valida hora
TEST(MonitorLogsTest, RejeitaHorasInvalidas) {
    EXPECT_FALSE(validar_hora(99, 99, 99));
    EXPECT_FALSE(validar_hora(12, 567, 11));
    EXPECT_FALSE(validar_hora(24, 60, 60));
    EXPECT_FALSE(validar_hora(58, 99, 10));
}

TEST(MonitorLogsTest, AceitaHorasValidas) {
    EXPECT_TRUE(validar_hora(23, 59, 59));
    EXPECT_TRUE(validar_hora(1, 1, 1));
    EXPECT_TRUE(validar_hora(12, 12, 12));
}

// Teste R5/R6: ler_log deve ignorar data correta
// no regex mas inválida no calendário
TEST(MonitorLogsTest, LerLogIgnoraDataInvalidaMesmoComRegexCerto) {
    std::vector<std::string> resultado =
        ler_log("Logs/pastaLogs1/log_sujo.txt");

    EXPECT_EQ(resultado.size(), 1);
}

// Teste R7: string deve ser menor que 100 caracteres
TEST(MonitorLogsTest, RejeitaStringInvalida) {
    EXPECT_FALSE(valida_string_info
        ("TESTEtesteTESTEtesteTESTEtesteTESTEtesteTESTEtesteTESTEtesteT"
         "ESTEtesteTESTEtesteTESTEtesteTESTEtesteTESTEteste"));
    EXPECT_FALSE(valida_string_info
        ("crashCRASHcrashCRASHcrashCRASHcrashCRASHcrashCRASHcrashCRA"
         "SHcrashCRASHcrashCRASHcrashCRASHcrashCRASHcrashCRASH"));
}

TEST(MonitorLogsTest, AceitaStringValida) {
    EXPECT_TRUE(valida_string_info("Log bom"));
    EXPECT_TRUE(valida_string_info("Log Ruim"));
}

TEST(MonitorLogsTest, LerLogIgnoraStringGrande) {
    std::vector<std::string> resultado =
        ler_log("Logs/pastaLogs1/log_sujo.txt");

    EXPECT_EQ(resultado.size(), 1);
}

// Teste R8: Verificar se o arquivo de destino existe e criar se não existir
TEST(MonitorLogsTest, DetectaQueDestinoNaoExiste) {
    bool existe = arquivo_existe("Logs/total_log_inexistente.txt");
    EXPECT_FALSE(existe);
}

TEST(MonitorLogsTest, DetectaQueDestinoExiste) {
    bool existe = arquivo_existe("Logs/logs.txt");
    EXPECT_TRUE(existe);
}

TEST(MonitorLogsTest, CriaArquivoSeNaoExistir) {
    std::string caminho_teste = "Logs/total_log_teste_r8.txt";
    std::remove(caminho_teste.c_str());
    criar_destino_se_nao_existir(caminho_teste);
    EXPECT_TRUE(arquivo_existe(caminho_teste));
    std::remove(caminho_teste.c_str());
}

// Teste R9: Comparação cronológica de registros de log (veio antes)
TEST(MonitorLogsTest, IdentificaLinhaCronologicamenteMaisAntiga) {
    EXPECT_TRUE(veio_antes("31/12/2025 23:59:59 Log antigo",
        "01/01/2026 00:00:00 Log novo"));
    EXPECT_TRUE(veio_antes("15/01/2026 12:00:00 Log antigo",
        "15/02/2026 12:00:00 Log novo"));
    EXPECT_TRUE(veio_antes("14/01/2026 12:00:00 Log antigo",
        "15/01/2026 12:00:00 Log novo"));
    EXPECT_TRUE(veio_antes("16/01/2026 08:00:00 Mais cedo",
        "16/01/2026 14:30:00 Mais tarde"));
}

TEST(MonitorLogsTest, RejeitaSeForMaisNovaOuIgual) {
    std::string antiga = "16/01/2026 10:00:00 Registro A";
    std::string nova = "16/01/2026 11:00:00 Registro B";

    EXPECT_FALSE(veio_antes(nova, antiga));
    EXPECT_FALSE(veio_antes(antiga, antiga));
}

// Se a data nova for menor que a menor do destino,
// o registro entra no topo (início do cache/vetor) e atualiza o arquivo.
TEST(MonitorLogsTest, InsereNoInicioDoDestinoSeForMaisAntigo) {
    std::string caminho_destino = "Logs/total_log_teste_r9.txt";

    {
        std::ofstream arquivo(caminho_destino);
        arquivo << "15/01/2026 10:00:00 Log do Meio\n";
        arquivo << "16/01/2026 11:00:00 Log Recente\n";
    }

    std::string linha_ultra_antiga = "31/12/2025 23:59:59 Log Antigo do Topo";

    inserir_linha_ordenada(caminho_destino, linha_ultra_antiga);

    std::ifstream arquivo_leitura(caminho_destino);
    std::string primeira_linha;
    std::getline(arquivo_leitura, primeira_linha);

    EXPECT_EQ(primeira_linha, linha_ultra_antiga);

    std::remove(caminho_destino.c_str());
}

// Teste R10: Comparação cronológica de registros de log (veio depois)
TEST(MonitorLogsTest, InsereNoFinalDoDestinoSeForMaisNovo) {
    std::string caminho_destino = "Logs/total_log_teste_r10.txt";
    {
        std::ofstream arquivo(caminho_destino);
        arquivo << "15/01/2026 10:00:00 Log Antigo\n";
        arquivo << "16/01/2026 11:00:00 Log do Meio\n";
    }

    std::string linha_nova = "17/01/2026 15:00:00 Log Recente";
    inserir_linha_ordenada(caminho_destino, linha_nova);
    std::ifstream arquivo_leitura(caminho_destino);
    std::string linha_atual;
    std::string ultima_linha;

    int total_linhas = 0;
    while (std::getline(arquivo_leitura, linha_atual)) {
        if (!linha_atual.empty()) {
            ultima_linha = linha_atual;
            total_linhas++;
        }
    }

    EXPECT_EQ(total_linhas, 3);
    EXPECT_EQ(ultima_linha, linha_nova);

    std::remove(caminho_destino.c_str());
}

// Teste R11: Inserção no meio do cache mantendo a ordem cronológica
TEST(MonitorLogsTest, InsereNoMeioDoDestinoOrdenado) {
    std::string caminho_destino = "Logs/total_log_teste_r11.txt";

    {
        std::ofstream arquivo(caminho_destino);
        arquivo << "01/01/2026 10:00:00 Log Muito Antigo\n";
        arquivo << "31/12/2026 23:59:59 Log Super Novo\n";
    }

    std::string linha_intermediaria = "15/06/2026 12:00:00 Log do Meio do Ano";

    inserir_linha_ordenada(caminho_destino, linha_intermediaria);

    std::ifstream arquivo_leitura(caminho_destino);
    std::vector<std::string> linhas_salvas;
    std::string linha_atual;

    while (std::getline(arquivo_leitura, linha_atual)) {
        if (!linha_atual.empty()) {
            linhas_salvas.push_back(linha_atual);
        }
    }

    EXPECT_EQ(linhas_salvas.size(), 3);

    if (linhas_salvas.size() == 3) {
        EXPECT_EQ(linhas_salvas[0], "01/01/2026 10:00:00 Log Muito Antigo");
        EXPECT_EQ(linhas_salvas[1], linha_intermediaria);
        EXPECT_EQ(linhas_salvas[2], "31/12/2026 23:59:59 Log Super Novo");
    }

    // limpa
    std::remove(caminho_destino.c_str());
}

// Teste R12: ignora log duplicado e não insere no cache
TEST(MonitorLogsTest, IgnoraLogDuplicado) {
    std::string caminho_destino = "Logs/total_log_teste_r12.txt";

    {
        std::ofstream arquivo(caminho_destino);
        arquivo << "10/01/2026 10:00:00 Log A\n";
        arquivo << "15/01/2026 10:00:00 Log B (Alvo)\n";
        arquivo << "20/01/2026 10:00:00 Log C\n";
    }

    std::string linha_duplicada = "15/01/2026 10:00:00 Log B (Alvo)";
    inserir_linha_ordenada(caminho_destino, linha_duplicada);

    std::ifstream arquivo_leitura(caminho_destino);
    std::vector<std::string> linhas_salvas;
    std::string linha_atual;

    while (std::getline(arquivo_leitura, linha_atual)) {
        if (!linha_atual.empty()) {
            linhas_salvas.push_back(linha_atual);
        }
    }

    EXPECT_EQ(linhas_salvas.size(), 3);

    // limpa
    std::remove(caminho_destino.c_str());
}

// Teste de cobertura Final: processar_todos_os_logs
TEST(MonitorLogsTest, ProcessaTodosOsLogsEVerificaMerge) {
    processar_todos_os_logs("");

    std::string caminho_indice = "Logs/indice_teste_gcov.txt";
    std::string caminho_alvo = "Logs/log_alvo_gcov.txt";
    std::string caminho_total = "Logs/total_log_alvo_gcov.txt";

    std::ofstream index(caminho_indice);
    index << caminho_alvo << "\n";
    index.close();

    std::ofstream alvo(caminho_alvo);
    alvo << "15/05/2026 12:00:00 Log para bater os 80 porcento no gcov\n";
    alvo.close();

    processar_todos_os_logs(caminho_indice);

    EXPECT_TRUE(arquivo_existe(caminho_total));

    std::remove(caminho_indice.c_str());
    std::remove(caminho_alvo.c_str());
    std::remove(caminho_total.c_str());
}
