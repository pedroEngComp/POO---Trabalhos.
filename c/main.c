#include <stdio.h>
#include <stdlib.h>
#include "compromisso.h"
#include "lista.h"
#include "relatorios.h"

int main() {

    FILE* posicoes = fopen("posicoes.txt", "r");
    if (posicoes == NULL) {
        perror("Erro ao abrir posicoes.txt");
        return 1;
    }

    int i, j, k, m;
    if (fscanf(posicoes, "%d\n%d\n%d\n%d", &i, &j, &k, &m) != 4) {
        fprintf(stderr, "Erro: Arquivo posicoes.txt em formato inválido.\n");
        fclose(posicoes);
        return 1;
    }
    fclose(posicoes);
    printf("Posições lidas: i=%d, j=%d, k=%d, m=%d\n", i, j, k, m);

    FILE* agenda = fopen("agenda.txt", "r");
    if (agenda == NULL) {
        perror("Erro ao abrir agenda.txt");
        return 1;
    }

    Lista* lista = iniciaLista();

    Compromisso* Compromisso;

    while ((Compromisso = instanciaCompromisso(agenda)) != NULL) {
        insertLista(lista, Compromisso);
    }
    fclose(agenda);

    if (lista->tamanho == 0) {
        printf("Aviso: Nenhum compromisso foi lido. Os relatórios ficarão vazios.\n");
    }

    Relatorios* resultados = conflictQsortmanagement(lista);
    
    if (resultados == NULL) {
        fprintf(stderr, "Erro fatal: falha ao processar relatórios (provavelmente alocação de memória).\n");
        freeLista(lista, freeCompromisso);
        return 1;
    }

    relatorioConfirmados(resultados->confirmados, resultados->tamA);
    relatorioAdiados(resultados->adiados, resultados->tamB);
    relatorioCancelados(resultados->cancelados, resultados->tamC);
    relatorioCompleto(resultados->completo, resultados->tamD);
    resultado(resultados, i, j, k, m);
    freeRelatorios(resultados);
    freeLista(lista, freeCompromisso);

    return 0;
}