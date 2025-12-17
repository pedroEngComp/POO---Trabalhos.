#ifndef UTILS_H
#define UTILS_H
#include <stdio.h>

/**
 * @brief função para ler a linha de um FILE, remove o \n no fim da linha.
 * @param f ponteiro do arquivo lido,
 * @param buffer buffer destino,
 * @param tamanho tamanho do buffer
 * @return 0 se sucesso, EOF se fim do arquivo.
  */
int rLinha(FILE* f, char* buffer, int tamanho);

/**
 * @brief Converte strings de data (dd/mm/aaaa) e hora (hh:mm) 
 * em um timestamp (segundos desde a época Unix).
 * @return O timestamp (long long).
 */
long long dataToTimestamp(char* data, char* hora);

/**
 * @brief Calcula o timestamp de término com base no início e duração.
 */
long long getFTimestamp(long long sTimestamp, int duracao);

/**
 * @brief Converte um timestamp de volta para uma string de data (dd/mm/aaaa).
 */
void timestampToData(long long timestamp, char* data, int tamanho);

/**
 * @brief Converte um timestamp de volta para uma string de hora (hh:mm).
 */
void timestampToHora(long long timestamp, char* hora, int tamanho);

#endif