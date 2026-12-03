#ifndef RELATORIO_CONFIG_H
#define RELATORIO_CONFIG_H

#define MAX_COLUNAS 10
#define MAX_TITULO 100

// Configuração de cada coluna
typedef struct {
    char nome_campo[30];
    int largura; // 'E', 'C', 'D'
} Coluna;

// Configuração geral do relatório
typedef struct{
    char titulo[MAX_TITULO];
    int largura_total;
    int tem_cabecalho;
    int tem_rodape;
    char alinhamento;
    int qtd_colunas;
    Coluna colunas[MAX_COLUNAS];
} RelatorioConfig;

void configurar_relatorio(RelatorioConfig *relatorio, int opcao);
void calcular_largura_cabecalho(RelatorioConfig *formatacao);
void imprimir_linha_horizontal(FILE *f, int largura_total, char delimitador);
void imprimir_celula_formatada(FILE *f, char alinhamento, int largura_coluna, const char *dado);
void imprimir_cabecalho(FILE *relatorio, RelatorioConfig *formatacao);
void formatar_relatorio(FILE *relatorio, RelatorioConfig *formatacao);

#endif