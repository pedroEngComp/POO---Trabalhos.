#define _XOPEN_SOURCE //necessario inicialização por estar sendo desenv. no windows. tive alguns problemas com isso.
#include "utils.h"
#include <string.h>
#include <time.h> //para strptime e mktime

int rLinha(FILE* f, char* buffer, int tamanho) {
    if (fgets(buffer, tamanho, f) == NULL) {
        return EOF; //fim de arquivo ou erro
    }

    size_t len = strcspn(buffer, "\n");
    buffer[len] = '\0';

    if (len > 0 && buffer[len - 1] == '\r') {
        buffer[len - 1] = '\0';
    }

    return 0;
}

long long dataToTimestamp( char* dateStr, char* timeStr) {
    struct tm tm = {0};
    char dateTimeStr[20]; //"dd/mm/aaaa hh:mm"
    
    sprintf(dateTimeStr, "%s %s", dateStr, timeStr);
    
    //formato: "dia/mês/ano hora:minuto"
    if (strptime(dateTimeStr, "%d/%m/%Y %H:%M", &tm) == NULL) {
        fprintf(stderr, "Erro ao converter data/hora: %s\n", dateTimeStr);
        return -1; 
    }
    
    return (long long)mktime(&tm);
}

long long getFTimestamp(long long iTimestamp, int duracao) {
    return iTimestamp + (duracao * 60);//converter minutos para segundos
}

void timestampToData(long long timestamp, char* date_buf, int buf_size) {
    time_t raw_time = (time_t)timestamp;
    struct tm* tm_info = localtime(&raw_time);
    strftime(date_buf, buf_size, "%d/%m/%Y", tm_info);
}

void timestampToHora(long long timestamp, char* time_buf, int buf_size) {
    time_t raw_time = (time_t)timestamp;
    struct tm* tm_info = localtime(&raw_time);
    strftime(time_buf, buf_size, "%H:%M", tm_info);
}
//ambas as ultimas funções não foram originais, não consegui pensar em alguma resolução própria para elas.
