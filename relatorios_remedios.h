#ifndef RELATORIOS_REMEDIOS_H
#define RELATORIOS_REMEDIOS_H
#include "relatorio_config.h"

typedef struct medicamento{
    char cod_medic[15];
    char nome[40];
    char qtd_estoque[20];
    char validade[11];
    char preco[10];
    struct medicamento *prox;
} Medicamento;

typedef struct Lista_Medicamentos{
    Medicamento *inicio;
    Medicamento *fim;
    int tamanho;
} Lista_Medicamentos;

void inicializar_medicamentos(Lista_Medicamentos *lista);
void registrar_medicamentos(Lista_Medicamentos *lista);
void liberar_medicamentos(Lista_Medicamentos *lista); 
void relatorio_remedios(FILE *relatorio, RelatorioConfig *formatacao);

#endif