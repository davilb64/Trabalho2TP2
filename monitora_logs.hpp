// Copyright 2026 Davi Lopes Brito

#ifndef MONITORA_LOGS_HPP_
#define MONITORA_LOGS_HPP_

#include <string>
#include <vector>

/**
 * @brief Função: ler_indice_logs
 *
 * Descrição: Lê o arquivo mestre de configuração e retorna uma lista com os
 * caminhos dos arquivos de log que devem ser monitorados.
 *
 * @param nome_arquivo string contendo o caminho do arquivo mestre (ex: "logs.txt").
 * @return Um std::vector de strings, onde cada elemento é uma linha do arquivo lido.
 * Retorna um vetor vazio se o arquivo não existir.
 *
 * @pre !nome_arquivo.empty()
 */
std::vector<std::string> ler_indice_logs(const std::string& nome_arquivo);

/**
 * @brief Função: ler_log
 *
 * Descrição: Lê o arquivo do log e retorna uma lista com as linhas de log.
 *
 * @param nome_log string contendo o caminho do arquivo de logs (ex: "log1.txt").
 * @return Um std::vector de strings, onde cada elemento é uma linha do arquivo lido.
 * Retorna um vetor vazio se o arquivo não existir.
 *
 * @pre !nome_log.empty()
 */
std::vector<std::string> ler_log(const std::string& nome_log);

/**
 * @brief Função: validar_formato_linha
 *
 * Descrição: Verifica se a string fornecida obedece à expressão regular.
 * A linha deve conter uma data válida, hora válida e uma string de até 100 caracteres.
 *
 * @param linha referência constante para a string da linha a ser validada.
 * @return true se a linha estiver no formato correto, e false caso contrário.
 *
 * @pre !linha.empty()
 */
bool validar_formato_linha(const std::string& linha);

/**
 * @brief Função: validar_data
 *
 * Descrição: Verifica se uma combinação de dia, mês e ano forma uma data válida no calendário.
 * Leva em consideração os limites de dias de cada mês (ex: meses de 30 ou 31 dias).
 *
 * @param dia número inteiro representando o dia.
 * @param mes número inteiro representando o mês.
 * @param ano número inteiro representando o ano.
 * @return true se a data for logicamente válida, e false caso contrário.
 *
 * @pre ano > 0
 */
bool validar_data(int dia, int mes, int ano);

/**
 * @brief Função: validar_hora
 *
 * Descrição: Verifica se uma combinação de hora, minuto e segundo forma uma hora válida.
 *
 * @param hora número inteiro representando a hora.
 * @param minuto número inteiro representando o minuto.
 * @param segundo número inteiro representando o segundo.
 * @return true se a hora for logicamente válida, e false caso contrário.
 *
 * @pre hora >= 0 && minuto >= 0 && segundo >= 0
 */
bool validar_hora(int hora, int minuto, int segundo);

/**
 * @brief Função: valida_string_info
 *
 * Descrição: Verifica se a string analisada tem tamanho menor ou igual a 100 caracteres.
 *
 * @param string_info string analisada.
 * @return true se a string for menor ou igual a 100, false caso contrário.
 *
 * @pre !string_info.empty()
 */
bool valida_string_info(const std::string& string_info);

/**
 * @brief Função: arquivo_existe
 *
 * Descrição: Verifica a existência de um arquivo no sistema de arquivos.
 *
 * @param caminho string contendo o caminho do arquivo a ser verificado.
 * @return true se o arquivo existir e puder ser aberto, e false caso contrário.
 *
 * @pre !caminho.empty()
 */
bool arquivo_existe(const std::string& caminho);

/**
 * @brief Função: criar_destino_se_nao_existir
 *
 * Descrição: Cria um arquivo vazio de destino se ele ainda não existir.
 *
 * @param caminho string contendo o caminho do arquivo a ser criado caso não exista.
 *
 * @pre !caminho.empty()
 */
void criar_destino_se_nao_existir(const std::string& caminho);

/**
 * @brief Função: veio_antes
 *
 * Descrição: Compara duas linhas de log válidas e determina se a primeira cronologicamente
 * aconteceu antes da segunda.
 *
 * @param linha1 primeira linha de log a ser comparada.
 * @param linha2 segunda linha de log a ser comparada.
 * @return true se a linha1 for mais antiga que a linha2, e false caso contrário.
 *
 * @pre !linha1.empty() && !linha2.empty()
 */
bool veio_antes(const std::string& linha1, const std::string& linha2);

/**
 * @brief Função: inserir_linha_ordenada
 *
 * Descrição: Gerencia a inserção de uma nova linha de log no arquivo de destino de forma ordenada.
 * Lê os dados existentes para a memória (cache), avalia a cronologia e escreve de volta.
 *
 * @param caminho_destino caminho do arquivo total_logX.txt.
 * @param nova_linha a linha de log validada que será inserida.
 *
 * @pre !caminho_destino.empty() && !nova_linha.empty()
 */
void inserir_linha_ordenada(const std::string& caminho_destino,
    const std::string& nova_linha);

/**
 * @brief Função: processar_todos_os_logs
 *
 * Descrição: Função principal. Lê o arquivo de índice, itera sobre
 * cada arquivo de log listado, processa as linhas válidas e as insere
 * de forma ordenada nos respectivos arquivos de destino (prefixo "total_").
 *
 * @param arquivo_indice string contendo o caminho do arquivo com a lista de logs.
 *
 * @pre !arquivo_indice.empty()
 */
void processar_todos_os_logs(const std::string& arquivo_indice);

#endif  // MONITORA_LOGS_HPP_
