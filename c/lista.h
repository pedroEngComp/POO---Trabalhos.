#ifndef LISTA_H
#define LISTA_H

//Lista generica(void):
typedef struct No{    
    void *dado;
    struct No *proximo;

}No;

//Cabeça da lista:
typedef struct {
    No* cabeca;
    int tamanho;
}Lista;

//assinaturas:
/**@brief função que inicia uma lista*/
Lista *iniciaLista();

/**@brief função que serve para tornar possivel o uso da função qsort, nativa em c, ao traduzir os valores para tipo array, possibilitando o armazenamento e uso posterior*/
void** arrayList(const Lista *lista);

/**@brief função que insere o dado na lista*/
void insertLista(Lista *lista, void *data);

/**@brief função que libera o ponteiro de cabeça da lista e libera a lista dentro de um dado, ex: free Aula
*@param lista lista inicializada
*@param freeData função generica que libera memória, chamada de forma tambem genérica
*/
void freeLista(Lista *lista, void (*freeData)(void*));

#endif
