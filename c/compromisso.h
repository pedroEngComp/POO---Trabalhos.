#ifndef COMPROMISSO_H
#define COMPROMISSO_H
#include <stdio.h>

//enumeração para uso de memória otimizado
typedef enum {
    AULA,
    ORIENTACAO,
    REUNIAO,
    EVENTO,
    PARTICULAR
} TipoCompromisso;

//definição generica, com valores que podem ser incialiados em todos os compromissos.
typedef struct {

    //dados comuns e de identificacao:
    int id;
    TipoCompromisso tipo;
    char descricao[100];

    char dataInicio[11];
    char horaInicio[6];
    
    //dados de duração:
    int duracaoMinutos;

    //dados de prioridade:
    int grauPrioridade;
    int adiavel;//1-true, 0-false.

    //dados para calculo:
    int fatorI;
    int fatorF;
    int prioridadeCalculada;

    //pendente:
    long long iTimestamp; // Para comparações rápidas de data/hora
    long long fTimestamp;   // Para detecção de conflitos
    int fPrioridadeInstancia;
    char descricaoInstancia[100]; // Para ordenação alfabética

    //dados de relatório:
    char dataFim[11];
    char horaFim[6];

    //polimorfismo: dados para funções de chamada igual à cada caso.
    int (*getPrioridadeFinal)(void* self);
    char* (*getDescricao)(void* self);
    void (*printRelatorioCompleto)(void* self, FILE* file);

    //id do vencedor do conflito de horario.
    int idConflito;

} Compromisso;

//definição especifica para uso na definição generica 
typedef struct {
    
    Compromisso base;
    char disciplina[51];
    char tipoCurso[20];
    
} DadosAula;

//definição especifica para uso na definição generica
typedef struct {
    
    Compromisso base;
    char orientado[51];
    char tipoCurso[20];
    char dataDefesa[11]; 
    char horaDefesa[6];  
    
} DadosOrientacao;

//definição especifica para uso na definição generica
typedef struct {
    
    Compromisso base;
    char assunto[51];
    
} DadosReuniao;

//definição especifica para uso na definição generica
typedef struct {

    Compromisso base;
    char evento[51];
    char local[51];
    
} DadosEvento;

//definição especifica para uso na definição generica
typedef struct {

    Compromisso base;
    char motivo[51];
    char local[51];
    
} DadosParticular;

/**@brief função instanciadora, similar aos setters em java*/
Compromisso* instanciaCompromisso(FILE* file);

/**@brief função de limpeza*/
void freeCompromisso(void* dado);




#endif
