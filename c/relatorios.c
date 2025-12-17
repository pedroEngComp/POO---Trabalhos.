#include "relatorios.h"
#include "compromisso.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//extrair compromisso por ponteiro genérico
Compromisso* getCompromisso(const void *c){
    return *((Compromisso**)c);
}

int getPesoTipo(TipoCompromisso tipo) {
    switch(tipo){
        case REUNIAO: return 5;
        case EVENTO: return 4;
        case AULA: return 3;
        case PARTICULAR: return 2;
        case ORIENTACAO: return 1;
        default: return 0;
    }
}

//cpmaradores principais para o qsort
int comparaPrioridadePrincipal(const void* a, const void* b) {
    Compromisso* ca = getCompromisso(a);
    Compromisso* cb = getCompromisso(b);

    if (ca->fPrioridadeInstancia > cb->fPrioridadeInstancia) return -1;
    if (ca->fPrioridadeInstancia < cb->fPrioridadeInstancia) return 1;

    if (ca->iTimestamp < cb->iTimestamp) return -1;
    if (ca->iTimestamp > cb->iTimestamp) return 1;

    int pesoA = getPesoTipo(ca->tipo);
    int pesoB = getPesoTipo(cb->tipo);
    if (pesoA > pesoB) return -1;
    if (pesoA < pesoB) return 1;

    return strcmp(ca->descricaoInstancia, cb->descricaoInstancia);
}

//comparadores específicos para cada relatório final:

//comparação por Data/Hora crescente
int comparaConfirmados(const void* a, const void* b){
    Compromisso* ca = getCompromisso(a);
    Compromisso* cb = getCompromisso(b);
    if(ca->iTimestamp < cb->iTimestamp) return -1;
    if(ca->iTimestamp > cb->iTimestamp) return 1;
    return 0;
}
//comparação por Prioridade decrescente
int comparaAdiados(const void* a, const void* b){
    Compromisso* ca = getCompromisso(a);
    Compromisso* cb = getCompromisso(b);
    if(ca->fPrioridadeInstancia > cb->fPrioridadeInstancia) return -1;
    if(ca->fPrioridadeInstancia < cb->fPrioridadeInstancia) return 1;
    return 0;
}
//comparação por duração crescente
int comparaCancelados(const void* a, const void* b){
    Compromisso* ca = getCompromisso(a);
    Compromisso* cb = getCompromisso(b);
    if(ca->duracaoMinutos < cb->duracaoMinutos) return -1;
    if(ca->duracaoMinutos > cb->duracaoMinutos) return 1;
    return 0;
}
//comparação por ID crescente
int comparaCompletos(const void* a, const void* b){
    Compromisso* ca = getCompromisso(a);
    Compromisso* cb = getCompromisso(b);
    if(ca->id < cb->id) return -1;
    if(ca->id > cb->id) return 1;
    return 0;
}

//check de conflito nos horarios
int conflitoCheck(const Compromisso* ca, const Compromisso* cb){
    // (InicioA < FimB) && (InicioB < FimA)
    return (ca->iTimestamp < cb->fTimestamp) &&
           (cb->iTimestamp < ca->fTimestamp);
}

//algoritimo principal de gerenciamento de conflitos
Relatorios* conflictQsortmanagement(const Lista* listaprincipal){

    //converter lista para array para usar o qsort
    void** todosCompromissos = arrayList(listaprincipal);
    int total = listaprincipal->tamanho;

    //ordenar com os maiores pelo topo
    qsort(todosCompromissos, total, sizeof(void*), comparaPrioridadePrincipal);

    //listas temporarias para os resultados
    Lista* ListaConfirmados = iniciaLista();
    Lista* ListaAdiados = iniciaLista();
    Lista* ListaCancelados = iniciaLista();

    //algoritimo de filtragem
    for(int i = 0; i < total; i++){
        Compromisso* atual = (Compromisso*)todosCompromissos[i];
        Compromisso* conflitoVencedor = NULL;
        int temConflito = 0;

        //conflito com os já confirmados
        No* no = ListaConfirmados->cabeca;
        while(no != NULL){
            Compromisso* confirmado = (Compromisso*)no->dado;
            
            if(conflitoCheck(atual, confirmado)){
                temConflito = 1;
                conflitoVencedor = confirmado;
                break;//tem conflito, não precisa continuar
            }
            no = no->proximo;
        }

        if(!temConflito){
            insertLista(ListaConfirmados, atual);
        } else {
            //id vencedor do conflito
            atual->idConflito = conflitoVencedor->id;
            
            if(atual->adiavel){
                insertLista(ListaAdiados, atual);
            } else {
                insertLista(ListaCancelados, atual);
            }
        }
    }

    void** Confirmados = arrayList(ListaConfirmados);
    void** Adiados = arrayList(ListaAdiados);
    void** Cancelados = arrayList(ListaCancelados);

    //ordenação final dos arrays de relatórios.
    if(Confirmados) qsort(Confirmados, ListaConfirmados->tamanho, sizeof(void*), comparaConfirmados);
    if(Adiados) qsort(Adiados, ListaAdiados->tamanho, sizeof(void*), comparaAdiados);
    if(Cancelados) qsort(Cancelados, ListaCancelados->tamanho, sizeof(void*), comparaCancelados);
    qsort(todosCompromissos, total, sizeof(void*), comparaCompletos);

    Relatorios* resultados = (Relatorios*)malloc(sizeof(Relatorios));
    resultados->confirmados = Confirmados;
    resultados->tamA = ListaConfirmados->tamanho;
    resultados->adiados = Adiados;
    resultados->tamB = ListaAdiados->tamanho;
    resultados->cancelados = Cancelados;
    resultados->tamC = ListaCancelados->tamanho;
    resultados->completo = todosCompromissos;
    resultados->tamD = total;

    freeLista(ListaConfirmados, NULL);
    freeLista(ListaAdiados, NULL);
    freeLista(ListaCancelados, NULL);

    return resultados;
}
//funções de impressão dos relatórios finais.
void relatorioConfirmados(void** array, int tamanho){
    FILE* f = fopen("relatconfirmados.txt", "w");
    if(!f) return;
    for (int i = 0 ; i < tamanho; i++){
        Compromisso* c =(Compromisso*)array[i];
        fprintf(f, "%s %s\n%06d\n%s", c->dataInicio, c->horaInicio, c->id, c->descricaoInstancia);
        fprintf(f, "\n\n");
        if (i == tamanho -1) fseek(f, -1, SEEK_CUR);
    }
    fclose(f);
}

void relatorioAdiados(void** array, int tamanho){
    FILE* f = fopen("relatadiados.txt", "w");
    if(!f) return;
    for (int i = 0 ; i < tamanho; i++){
        Compromisso* c =(Compromisso*)array[i];
        fprintf(f, "%06d\n%s\n%d\n%06d", c->id, c->descricaoInstancia, c->fPrioridadeInstancia, c->idConflito);
        fprintf(f, "\n\n");
    }
    fclose(f);
}

void relatorioCancelados(void** array, int tamanho){
    FILE* f = fopen("relatcancelados.txt", "w");
    if(!f) return;
    for (int i = 0 ; i < tamanho; i++){
        Compromisso* c =(Compromisso*)array[i];
        fprintf(f, "%06d\n%s\n%d\n%06d", c->id, c->descricaoInstancia, c->fPrioridadeInstancia, c->idConflito);
        fprintf(f, "\n\n");
    }
    fclose(f);
}

void relatorioCompleto(void** array, int size) {
    FILE* f = fopen("relatcompromissos.txt", "w");
    if (!f) return;
    for (int i = 0; i < size; i++) {
        Compromisso* c = (Compromisso*)array[i];
        c->printRelatorioCompleto(c, f);
        if (i < size - 1) fprintf(f, "\n");
    }
    fclose(f);
}

void resultado(const Relatorios *relatorio, int i, int j, int k, int m){
    // os indices do arquivo começam em 1
    i--; j--; k--; m--; 

    long long total = 0;
    
    if(relatorio->confirmados && i >= 0 && i < relatorio->tamA) 
        total += getCompromisso(&relatorio->confirmados[i])->duracaoMinutos;
        
    if(relatorio->adiados && j >= 0 && j < relatorio->tamB) 
        total += getCompromisso(&relatorio->adiados[j])->duracaoMinutos;
        
    if(relatorio->cancelados && k >= 0 && k < relatorio->tamC) 
        total += getCompromisso(&relatorio->cancelados[k])->duracaoMinutos;
        
    if(relatorio->completo && m >= 0 && m < relatorio->tamD) 
        total += getCompromisso(&relatorio->completo[m])->duracaoMinutos;

    FILE* f = fopen("resultado.txt", "w");
    if(!f) return;
    fprintf(f, "%lld", total);
    fclose(f);
}

//por fim, libera a memoria alocada para os relatórios.
void freeRelatorios(Relatorios* rel){
    if(rel){
        if(rel->confirmados) free(rel->confirmados);
        if(rel->adiados) free(rel->adiados);
        if(rel->cancelados) free(rel->cancelados);
        if(rel->completo) free(rel->completo);
        free(rel);
    }
}