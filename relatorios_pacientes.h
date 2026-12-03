#ifndef RELATORIO_PACIENTES_H
#define RELATORIO_PACIENTES_H
#include "relatorio_config.h"

typedef struct Paciente{
    char id_paciente[15]; //Chave primaria;
    char nome[50];
    char idade[4];
    char sexo[2];
    char cpf[12];
    char convenio[30];
    struct Paciente *prox;
} Paciente;

typedef struct Lista_Pacientes{
    Paciente *inicio;
    Paciente *fim;
    int tamanho;
} Lista_Pacientes;

void inicializar_pacientes(Lista_Pacientes *lista);
void registrar_pacientes(Lista_Pacientes *lista);
char* buscar_paciente_por_id(Lista_Pacientes *pacientes, const char *id_procurado);
void liberar_pacientes(Lista_Pacientes *lista);
void relatorio_pacientes(FILE *relatorio, RelatorioConfig *formatacao);

#endif