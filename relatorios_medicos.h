#ifndef RELATORIO_MEDICOS_H
#define RELATORIO_MEDICOS_H
#include "relatorio_config.h"

typedef struct Medico{
    char crm[20];
    char nome[50];
    char especialidade[30];
    char valor_consulta[10];
    char faturamento[15];
    struct Medico *prox;
} Medico;

typedef struct Lista_Medicos{
    Medico *inicio;
    Medico *fim;
    int tamanho;
} Lista_Medicos;

typedef struct Atendimento{
    char id_atd[15];
    char id_pac[15];
    char crm[20];
    char data[11];
    char diagnostico[100];
    char cod_medic[15];
    char nome_pac[50];
    char nome_medico[50];
    char nome_remedio[50];
    struct Atendimento *prox;
} Atendimento;

typedef struct Lista_Atendimentos{
    Atendimento *inicio;
    Atendimento *fim;
    int tamanho;
} Lista_Atendimentos;

void inicializar_medicos(Lista_Medicos *lista);
void inicializar_atendimentos(Lista_Atendimentos *lista);

void registrar_medicos(Lista_Medicos *lista);
void registrar_atendimentos(Lista_Atendimentos *lista);
void liberar_medicos(Lista_Medicos *lista);
void liberar_atendimentos(Lista_Atendimentos *lista);

void relatorio_medicos(FILE *relatorio, RelatorioConfig *formatacao);

#endif