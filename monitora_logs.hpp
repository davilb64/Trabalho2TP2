// Copyright 2026 Davi Lopes Brito

#ifndef MONITORA_LOGS_HPP_
#define MONITORA_LOGS_HPP_

#include <string>
#include <vector>

/****
* Função: ler_indice_logs
* Descrição
* Lê o arquivo mestre de configuração e retorna uma lista com os
* caminhos dos arquivos de log que devem ser monitorados.
* Parâmetros
* nome_arquivo - string contendo o caminho do arquivo mestre (ex: "logs.txt").
* Valor retornado
* Um std::vector de strings, onde cada elemento é uma linha do arquivo lido.
* Retorna um vetor vazio se o arquivo não existir.
* Assertiva de entrada
* nome_arquivo não deve ser uma string vazia.
******/
std::vector<std::string> ler_indice_logs(const std::string& nome_arquivo);

/****
* Função: ler_log
* Descrição
* Lê o arquivo do log e retorna uma lista com as
* linhas de log.
* Parâmetros
* nome_log - string contendo o caminho do arquivo de logs (ex: "log1.txt").
* Valor retornado
* Um std::vector de strings, onde cada elemento é uma linha do arquivo lido.
* Retorna um vetor vazio se o arquivo não existir.
* Assertiva de entrada
* nome_log não deve ser uma string vazia.
******/
std::vector<std::string> ler_log(const std::string& nome_log);


#endif  // MONITORA_LOGS_HPP_
