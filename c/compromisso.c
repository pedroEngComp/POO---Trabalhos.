#include "compromisso.h"
#include "utils.h"
#include <stdlib.h>
#include <string.h>
#include <time.h> // Para conversão de data/hora

int getPrioridadeAula(void *A){
    DadosAula* aula = (DadosAula*)A;
    return aula->base.grauPrioridade * 2;
}

int getPrioridadeOrientacao(void *A){
    DadosOrientacao* orientacao = (DadosOrientacao*)A;
    int fator = 1;
    if (!orientacao->base.adiavel)
    fator += 1;
    return orientacao->base.grauPrioridade * fator;
}

int getPrioridadeReuniao(void *A){
    DadosReuniao* reuniao = (DadosReuniao*)A;
    int fator = 4;
    if (!reuniao->base.adiavel)
    fator += 1;
    return reuniao->base.grauPrioridade * fator;
}

int getPrioridadeEvento(void *A){
    DadosEvento* evento = (DadosEvento*)A;
    return evento->base.grauPrioridade * 3;
}

int getPrioridadeParticular(void *A){
    DadosParticular* particular = (DadosParticular*)A;
    int fator = 2;
    if(!particular->base.adiavel)
    fator += 1;
    return particular->base.grauPrioridade * fator;
}

char* getDescriçãoAula(void* A){
    DadosAula* aula = (DadosAula*)A;
    sprintf(aula->base.descricaoInstancia, "Aula de %s", aula->disciplina);
    return aula->base.descricaoInstancia;
}

char* getDescriçãoOrientacao(void* A){
    DadosOrientacao* orientacao = (DadosOrientacao*)A;
    sprintf(orientacao->base.descricaoInstancia, "Orientação de %s", orientacao->orientado);
    return orientacao->base.descricaoInstancia;
}

char* getDescriçãoReuniao(void* A){
    DadosReuniao* reuniao = (DadosReuniao*)A;
    sprintf(reuniao->base.descricaoInstancia, "Reunião de Departamento");
    return reuniao->base.descricaoInstancia;
}

char* getDescriçãoEvento(void* A){
    DadosEvento* evento = (DadosEvento*)A;
    sprintf(evento->base.descricaoInstancia, "%s", evento->evento);
    return evento->base.descricaoInstancia;
}

char* getDescriçãoParticular(void* A){
    DadosParticular* particular = (DadosParticular*)A;
    sprintf(particular->base.descricaoInstancia, "%s", particular->motivo);
    return particular->base.descricaoInstancia;
}

void basePrint(Compromisso* base, FILE* f){
    fprintf(f, "%06d: %s\n", base->id, base->descricaoInstancia);
    fprintf(f, "Início: %s %s\n", base->dataInicio, base->horaInicio);
    fprintf(f, "Fim: %s %s\n", base->dataFim, base->horaFim);
    fprintf(f, "Prioridade: %d\n", base->fPrioridadeInstancia);

}

static void aulaPrint(void* A, FILE* f) {
    DadosAula* aula = (DadosAula*)A;
    basePrint(&aula->base, f);
    fprintf(f, "Nivel: %s\n", aula->tipoCurso);
}

static void orientacaoPrint(void* A, FILE* f) {
    DadosOrientacao* orientacao = (DadosOrientacao*)A;
    basePrint(&orientacao->base, f);
    fprintf(f, "Nivel: %s\n", orientacao->tipoCurso);
    fprintf(f, "Assunto: %s\n", orientacao->dataDefesa);
}

static void reuniaoPrint(void* A, FILE* f) {
    DadosReuniao* reuniao = (DadosReuniao*)A;
    basePrint(&reuniao->base, f);
    fprintf(f, "Assunto: %s\n", reuniao->assunto);

}

static void eventoPrint(void* A, FILE* f) {
    DadosEvento* evento = (DadosEvento*)A;
    basePrint(&evento->base, f);
    fprintf(f, "Local: %s\n", evento->local);
}

static void particularPrint(void* A, FILE* f) {
    DadosParticular* particular = (DadosParticular*)A;
    basePrint(&particular->base, f);
    fprintf(f, "Local: %s\n", particular->local);
}

//função para calcular e armazenar em Instâncias os valores (similar aos setters em JAVA).
void preInstancia(Compromisso* base){

    //bloco instanciando os valores especificos com as funções polimorficas.
    base->iTimestamp = dataToTimestamp(base->dataInicio, base->horaInicio);
    base->fTimestamp = getFTimestamp(base->iTimestamp, base->duracaoMinutos);
    base->fPrioridadeInstancia = base->getPrioridadeFinal(base);
    base->getDescricao(base);

    timestampToData(base->fTimestamp, base->dataFim, 11);
    timestampToHora(base->fTimestamp, base->horaFim, 6);

    base->idConflito = -1;
}

Compromisso* instanciaAula(FILE* f, int id){
    DadosAula* aula = (DadosAula*)malloc(sizeof(DadosAula));
    if(!aula)
        exit(1);

    aula->base.id = id;
    aula->base.tipo = AULA;
    aula->base.adiavel = 0;

    char buffer[256];

    rLinha(f, buffer, 256);
    sscanf(buffer, "%10s %5s", aula->base.dataInicio, aula->base.horaInicio);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &aula->base.duracaoMinutos);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%49[^\n]", aula->disciplina);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%19s", aula->tipoCurso); 

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &aula->base.grauPrioridade);
    
    aula->base.getPrioridadeFinal = getPrioridadeAula;
    aula->base.getDescricao = getDescriçãoAula;
    aula->base.printRelatorioCompleto = aulaPrint;

    return (Compromisso*)aula;
}

Compromisso* instanciaOrientacao(FILE* f, int id){
    DadosOrientacao* orientacao = (DadosOrientacao*)malloc(sizeof(DadosOrientacao));
    if(!orientacao)
        exit(1);

    orientacao->base.id = id;
    orientacao->base.tipo = ORIENTACAO;
    orientacao->base.adiavel = 0;

    char buffer[256];
    char adiavel[7];

    rLinha(f, buffer, 256);
    sscanf(buffer, "%10s %5s", orientacao->base.dataInicio, orientacao->base.horaInicio);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &orientacao->base.duracaoMinutos);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%6s", adiavel);
    orientacao->base.adiavel = (strcmp(adiavel, "true")==0) ? 1 : 0;

    rLinha(f, buffer, 256);
    sscanf(buffer, "%49[^\n]", orientacao->orientado); 

    rLinha(f, buffer, 256);
    sscanf(buffer, "%19s", orientacao->tipoCurso); 

    rLinha(f, buffer, 256);
    sscanf(buffer, "%49[^\n]", orientacao->dataDefesa);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &orientacao->base.grauPrioridade);

    orientacao->base.getPrioridadeFinal = getPrioridadeOrientacao;
    orientacao->base.getDescricao = getDescriçãoOrientacao;
    orientacao->base.printRelatorioCompleto = orientacaoPrint;

    return (Compromisso*)orientacao;
}

Compromisso* instanciaReuniao(FILE* f, int id){
    DadosReuniao* reuniao = (DadosReuniao*)malloc(sizeof(DadosReuniao));
    if(!reuniao)
        exit(1);

    reuniao->base.id = id;
    reuniao->base.tipo = REUNIAO;
    reuniao->base.adiavel = 0;

    char buffer[256];
    char adiavel[7];

    rLinha(f, buffer, 256);
    sscanf(buffer, "%10s %5s", reuniao->base.dataInicio, reuniao->base.horaInicio);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &reuniao->base.duracaoMinutos);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%6s", adiavel);
    reuniao->base.adiavel = (strcmp(adiavel, "true")==0) ? 1 : 0;

    rLinha(f, buffer, 256);
    sscanf(buffer, "%49[^\n]", reuniao->assunto);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &reuniao->base.grauPrioridade);

    reuniao->base.getPrioridadeFinal = getPrioridadeReuniao;
    reuniao->base.getDescricao = getDescriçãoReuniao;
    reuniao->base.printRelatorioCompleto = reuniaoPrint;

    return (Compromisso*)reuniao;
}

Compromisso* instanciaEvento(FILE* f, int id){
    DadosEvento* evento = (DadosEvento*)malloc(sizeof(DadosEvento));
    if(!evento)
        exit(1);

    evento->base.id = id;
    evento->base.tipo = EVENTO;
    evento->base.adiavel = 0;

    char buffer[256];
    int duração_dias;

    rLinha(f, buffer, 256);
    sscanf(buffer, "%10s %5s", evento->base.dataInicio, evento->base.horaInicio);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &duração_dias);
    evento->base.duracaoMinutos = duração_dias * 24 * 60;

    rLinha(f, buffer, 256);
    sscanf(buffer, "%49[^\n]", evento->evento);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%49[^\n]", evento->local);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &evento->base.grauPrioridade);

    evento->base.getPrioridadeFinal = getPrioridadeEvento;
    evento->base.getDescricao = getDescriçãoEvento;
    evento->base.printRelatorioCompleto = eventoPrint;

    return (Compromisso*)evento;
}

Compromisso* instanciaParticular(FILE* f, int id){
    DadosParticular* particular = (DadosParticular*)malloc(sizeof(DadosParticular));
    if(!particular)
        exit(1);

    particular->base.id = id;
    particular->base.tipo = PARTICULAR;
    particular->base.adiavel = 0;

    char buffer[256];
    char adiavel[7];

    rLinha(f, buffer, 256);
    sscanf(buffer, "%10s %5s", particular->base.dataInicio, particular->base.horaInicio);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &particular->base.duracaoMinutos);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%6s", adiavel);
    particular->base.adiavel = (strcmp(adiavel, "true")==0) ? 1 : 0;

    rLinha(f, buffer, 256);
    sscanf(buffer, "%49[^\n]", particular->motivo);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%49[^\n]", particular->local);

    rLinha(f, buffer, 256);
    sscanf(buffer, "%d", &particular->base.grauPrioridade);

    particular->base.getPrioridadeFinal = getPrioridadeParticular;
    particular->base.getDescricao = getDescriçãoParticular;
    particular->base.printRelatorioCompleto = particularPrint;

    return (Compromisso*)particular;
}

Compromisso* instanciaCompromisso(FILE* file){
    char idBuffer[256];
    
    do {

        if (rLinha(file, idBuffer, sizeof(idBuffer)) == EOF) {
            return NULL;
        }

    } while (strlen(idBuffer) == 0); 

    
    char tipo = idBuffer[0];
    int id = atoi(&idBuffer[1]);

    Compromisso* novo = NULL;
    switch(tipo){
        case 'A':
        novo = instanciaAula(file, id);
        break;
        
        case 'O':
        novo = instanciaOrientacao(file, id);
        break;

        case 'R':
        novo = instanciaReuniao(file, id);
        break;

        case 'E':
        novo = instanciaEvento(file, id);
        break;
    
        case 'P':
        novo = instanciaParticular(file, id);
        break;
    
        default:

            fprintf(stderr, "Erro: tipo de compromisso desconhecido '%c' na linha: %s\n", tipo, idBuffer);
    }
    
    if(novo){
        preInstancia(novo);
    }
    return novo;
}

void freeCompromisso(void* data) {
    if (data) {
        free(data);
    }
}
