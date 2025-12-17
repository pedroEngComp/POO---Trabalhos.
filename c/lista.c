#include "lista.h"
#include <stdlib.h>
#include <stdio.h> // Para stderr

Lista* iniciaLista() {
    Lista* lista = (Lista*)malloc(sizeof(Lista));
    if (!lista) {
        fprintf(stderr, "Erro: Falha ao alocar memória para a lista.\n");
        exit(1);
    }
    lista->cabeca = NULL;
    lista->tamanho = 0;
    return lista;
}

void insertLista(Lista* lista, void* dado) {
    No* noNovo = (No*)malloc(sizeof(No));
    if (!noNovo) {
        fprintf(stderr, "Erro: Falha ao alocar memória para o nó.\n");
        exit(1);
    }
    noNovo->dado = dado;
    noNovo->proximo = NULL;

    if (lista->cabeca == NULL) {
        lista->cabeca = noNovo;
    } else {
        No* atual = lista->cabeca;
        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }
        atual->proximo = noNovo;
    }
    lista->tamanho++;
}

void** arrayList(const Lista* lista) {
    if (lista->tamanho == 0) {
        return NULL;
    }
    
    void** array = (void**)malloc(lista->tamanho * sizeof(void*));
    if (!array) {
         fprintf(stderr, "Erro: Falha ao alocar memória para o array da lista.\n");
         exit(1);
    }

    No* atual = lista->cabeca;
    for (int i = 0; i < lista->tamanho; i++) {
        array[i] = atual->dado;
        atual = atual->proximo;
    }
    return array;
}

void freeLista(Lista* lista, void (*free_data_func)(void*)) {
    No* atual = lista->cabeca;
    while (atual != NULL) {
        No* proximo = atual->proximo;
        if (free_data_func) {
            free_data_func(atual->dado); // Usa a função passada para liberar o dado
        }
        free(atual);
        atual = proximo;
    }
    free(lista);
}