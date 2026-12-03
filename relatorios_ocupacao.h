#ifndef RELATORIO_OCUPAÇAO_H
#define RELATORIO_OCUPAÇAO_H
#include "relatorio_config.h"

typedef struct Leito{
    char id_leito[15];
    char num_quarto[10];
    char ala[20];
    char tipo[20];
    char status[20];
    char id_pac[15]; // Chave estrangeira da tabela paciente.
    char nome_paciente[50]; // Substituir o id do paciente.
    struct Leito *prox;
} Leito;

typedef struct Lista_Leitos{
    Leito *inicio;
    Leito *fim;
    int tamanho;
} Lista_Leitos;

void inicializar_leitos(Lista_Leitos *lista);
void registrar_leitos(Lista_Leitos *lista);
void liberar_leitos(Lista_Leitos *lista);
void relatorio_ocupaçao(FILE* relatorio, RelatorioConfig* formatacao);

#endif