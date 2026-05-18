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
* !ler_indice_logs.empty()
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
* !nome_log.empty()
******/
std::vector<std::string> ler_log(const std::string& nome_log);


/****
* Função: validar_formato_linha
* Descrição
* Verifica se a string fornecida obedece à expressão regular.
* A linha deve conter uma data válida, hora válida e uma string de até 100 caracteres.
* Parâmetros
* linha - referência constante para a string da linha a ser validada.
* Valor retornado
* Retorna true se a linha estiver no formato correto, e false caso contrário.
* Assertiva de entrada
* !linha.empty()
******/
bool validar_formato_linha(const std::string& linha);

/****
* Função: validar_data
* Descrição
* Verifica se uma combinação de dia, mês e ano forma uma data válida no calendário.
* Leva em consideração os limites de dias de cada mês (ex: meses de 30 ou 31 dias).
* Parâmetros
* dia - número inteiro representando o dia.
* mes - número inteiro representando o mês.
* ano - número inteiro representando o ano.
* Valor retornado
* Retorna true se a data for logicamente válida, e false caso contrário.
* Assertiva de entrada
* ano > 0
******/
bool validar_data(int dia, int mes, int ano);

/****
* Função: validar_data
* Descrição
* Verifica se uma combinação de hora, minuto e segundo forma uma hora válida.
* Parâmetros
* hora - número inteiro representando a hora.
* minuto - número inteiro representando o minuto.
* segundo - número inteiro representando o segundo.
* Valor retornado
* Retorna true se a hora for logicamente válida, e false caso contrário.
* Assertiva de entrada
* hora || minuto || segundo < 0
******/
bool validar_hora(int hora, int minuto, int segundo);

/****
* Função: valida_string_info
* Descrição
* Verifica se a ‘string’ tem de ser menor que 100 caracteres.
* Parâmetros
* stringInfo - string analisada
* Valor retornado
* Retorna true se a string for menor que 100, false caso contrário.
* Assertiva de entrada
* string não pode ser vazia
******/
bool valida_string_info(const std::string& string_info);

/****
* Função: arquivo_existe
* Descrição
* Verifica a existência de um arquivo no sistema de arquivos.
* Parâmetros
* caminho - string contendo o caminho do arquivo a ser verificado.
* Valor retornado
* Retorna true se o arquivo existir e puder ser aberto, e false caso contrário.
* Assertiva de entrada
* !caminho.empty()
******/
bool arquivo_existe(const std::string& caminho);

/****
* Função: criar_destino_se_nao_existir
* Descrição
* Cria arquivo se o mesmo já não existir
* Parâmetros
* caminho - string contendo o caminho do arquivo a ser criado caso não exista.
* Valor retornado
* void
* Assertiva de entrada
* !caminho.empty()
******/
void criar_destino_se_nao_existir(const std::string& caminho);

/****
* Função: veio_antes
* Descrição
* Compara duas linhas de log válidas e determina se a primeira cronologicamente
* aconteceu antes da segunda.
* Parâmetros
* linha1 - primeira linha de log a ser comparada.
* linha2 - segunda linha de log a ser comparada.
* Valor retornado
* Retorna true se a linha1 for mais antiga que a linha2, e false caso contrário.
* Assertiva de entrada
* !linha1.empty() && !linha2.empty()
******/
bool veio_antes(const std::string& linha1, const std::string& linha2);

/****
* Função: inserir_linha_ordenada
* Descrição
* Gerencia a inserção de uma nova linha de log no arquivo de destino de forma ordenada.
* Lê os dados existentes para a memória (cache), avalia a cronologia e escreve de volta.
* Parâmetros
* caminho_destino - caminho do arquivo total_logX.txt
* nova_linha - a linha de log validada que será inserida
* Assertiva de entrada
* !caminho_destino.empty() && !nova_linha.empty()
******/
void inserir_linha_ordenada(const std::string& caminho_destino,
    const std::string& nova_linha);

/****
* Função: processar_todos_os_logs
* Descrição
* Função principal. Lê o arquivo de índice, itera sobre
* cada arquivo de log listado, processa as linhas válidas e as insere
* de forma ordenada nos respectivos arquivos de destino (prefixo "total_").
* Parâmetros
* arquivo_indice - string contendo o caminho do arquivo com a lista de logs.
* Valor retornado
* void.
* Assertiva de entrada
* !arquivo_indice.empty()
******/
void processar_todos_os_logs(const std::string& arquivo_indice);

#endif  // MONITORA_LOGS_HPP_
