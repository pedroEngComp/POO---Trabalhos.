#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "lista.h"

typedef struct {
    void** confirmados;
    int tamA;
    void** adiados;
    int tamB;
    void** cancelados;
    int tamC;
    void** completo; // O array principal, ordenado por ID
    int tamD;
} Relatorios;
/**
 * @brief função para resolver os conflitos de horario e ordenar as variaveis através de Qsort. armazena na struct e depois é transformado no relatório.
 * @param listaprincipal lista inicialiazada e armazenada com os devidos valores guardados
 * @return retorna para cada array independentemente do tipo tratado, os valores já organizados
 */
Relatorios* conflictQsortmanagement(const Lista* listaprincipal);

void relatorioConfirmados(void** array, int tamanho);
void relatorioAdiados(void** array, int tamanho);
void relatorioCancelados(void** array, int tamanho);
void relatorioCompleto(void** array, int tamanho);

/**@brief função que calcula o valor em resultado.txt*/
void resultado(const Relatorios* relatorios, int i, int j, int k, int m);

void freeRelatorios(Relatorios* relatorios);

#endif 
