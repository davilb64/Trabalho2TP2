// Copyright 2026 Davi Lopes Brito

#include "./monitora_logs.hpp"
#include <fstream>
#include <regex>  // NOLINT(build/c++11)
#include <string>
#include <vector>

static constexpr char kLogRegexPattern[] =
    R"(^([0-2]?[0-9]|3[01])/([0]?[1-9]|1[0-2])/([0-9]{4})\s+([01]?[0-9]|2[0-3]):([0-5][0-9]):([0-5][0-9])\s+(.{1,100})$)";

struct ComponentesLog {
    int dia;
    int mes;
    int ano;
    int hora;
    int minuto;
    int segundo;
    std::string info;
};

// Função auxiliar de leitura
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

// funcao auxiliar de escrita
static void escrever_linhas_arquivo(const std::string& caminho,
    const std::vector<std::string>& linhas) {
    if (caminho.empty()) {
        return;
    }

    std::ofstream arquivo(caminho);
    if (arquivo.is_open()) {
        for (const std::string& linha : linhas) {
            arquivo << linha << "\n";
        }
    }
}

// converte os pedaços da string para a struct ComponentesLog
static bool mapear_linha_log(const std::string& linha,
    ComponentesLog* componentes) {
    static const std::regex padrao(kLogRegexPattern);
    std::smatch matches;

    if (!std::regex_match(linha, matches, padrao)) {
        return false;
    }

    componentes->dia = std::stoi(matches[1].str());
    componentes->mes = std::stoi(matches[2].str());
    componentes->ano = std::stoi(matches[3].str());
    componentes->hora = std::stoi(matches[4].str());
    componentes->minuto = std::stoi(matches[5].str());
    componentes->segundo = std::stoi(matches[6].str());
    componentes->info = matches[7].str();

    return true;
}

// funcao auxiliar que une as validações (Regex + Data + Hora)
static bool linha_valida_completa(const std::string& linha) {
    if (linha.empty()) {
        return false;
    }

    ComponentesLog comp;
    if (!mapear_linha_log(linha, &comp)) {
        return false;
    }

    return validar_data(comp.dia, comp.mes, comp.ano) &&
           validar_hora(comp.hora, comp.minuto, comp.segundo) &&
           valida_string_info(comp.info);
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

    static const int dias_por_mes[] =
        {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int limite_dias = dias_por_mes[mes];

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

    ComponentesLog comp1;
    ComponentesLog comp2;

    if (!mapear_linha_log(linha1, &comp1) ||
        !mapear_linha_log(linha2, &comp2)) {
        return false;
    }

    if (comp1.ano != comp2.ano) return comp1.ano < comp2.ano;
    if (comp1.mes != comp2.mes) return comp1.mes < comp2.mes;
    if (comp1.dia != comp2.dia) return comp1.dia < comp2.dia;
    if (comp1.hora != comp2.hora) return comp1.hora < comp2.hora;
    if (comp1.minuto != comp2.minuto) return comp1.minuto < comp2.minuto;

    return comp1.segundo < comp2.segundo;
}

void inserir_linha_ordenada(const std::string& caminho_destino,
    const std::string& nova_linha) {
    if (caminho_destino.empty() ||
        nova_linha.empty()) {  // Assertiva de entrada
        return;
        }

    std::vector<std::string> cache = ler_linhas_arquivo(caminho_destino);

    // R12
    for (const std::string& linha_existente : cache) {
        if (!veio_antes(nova_linha, linha_existente) &&
            !veio_antes(linha_existente, nova_linha)) {
            return;  // descarta log duplicado
            }
    }

    // log inedito
    if (cache.empty() || veio_antes(nova_linha, cache.front())) {
        cache.insert(cache.begin(), nova_linha);

    } else if (veio_antes(cache.back(), nova_linha)) {
        cache.push_back(nova_linha);

    } else {
        for (auto i = cache.begin(); i != cache.end(); ++i) {
            if (veio_antes(nova_linha, *i)) {
                cache.insert(i, nova_linha);
                break;
            }
        }
    }

    escrever_linhas_arquivo(caminho_destino, cache);
}

void processar_todos_os_logs(const std::string& arquivo_indice) {
    if (arquivo_indice.empty()) {  // Assertiva de entrada
        return;
    }

    size_t pos_slash_indice = arquivo_indice.find_last_of("/\\");
    std::string diretorio_base = "";
    if (pos_slash_indice != std::string::npos) {
        diretorio_base = arquivo_indice.substr(0, pos_slash_indice + 1);
    }

    std::vector<std::string> caminhos = ler_indice_logs(arquivo_indice);

    for (const std::string& caminho_log : caminhos) {
        if (!arquivo_existe(caminho_log)) {
            continue;  // Se o log não existe, pula para o próximo
        }

        size_t pos_slash = caminho_log.find_last_of("/\\");
        std::string nome_arquivo = caminho_log;

        if (pos_slash != std::string::npos) {
            nome_arquivo = caminho_log.substr(pos_slash + 1);
        }

        std::string caminho_destino = diretorio_base + "total_" + nome_arquivo;

        std::vector<std::string> linhas_validas = ler_log(caminho_log);

        for (const std::string& linha : linhas_validas) {
            inserir_linha_ordenada(caminho_destino, linha);
        }
    }
}
