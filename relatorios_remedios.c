#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "relatorios_remedios.h"

void gerar_relatorio_remedios(FILE *relatorio, RelatorioConfig *formatacao, Lista_Medicamentos *lista);
static void ajustar_larguras(RelatorioConfig *formatacao, Lista_Medicamentos *lista);

void relatorio_remedios(FILE *relatorio, RelatorioConfig *formatacao)
{
    Lista_Medicamentos medicamentos;
    inicializar_medicamentos(&medicamentos);
    registrar_medicamentos(&medicamentos);
    ajustar_larguras(formatacao, &medicamentos);
    gerar_relatorio_remedios(relatorio, formatacao, &medicamentos);
    liberar_medicamentos(&medicamentos);
}

void gerar_relatorio_remedios(FILE *relatorio, RelatorioConfig *formatacao, Lista_Medicamentos *lista){
    formatar_relatorio(relatorio, formatacao);
    Medicamento *atual = lista->inicio;
    char alinhamento = formatacao->alinhamento;

    while(atual != NULL){
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[0].largura, atual->cod_medic);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[1].largura, atual->nome);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[2].largura, atual->qtd_estoque);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[3].largura, atual->validade);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[4].largura, atual->preco);
        
        fprintf(relatorio, "|\n");

        atual = atual->prox;
    }
    
    imprimir_linha_horizontal(relatorio, formatacao->largura_total, '-');
    imprimir_linha_horizontal(relatorio, formatacao->largura_total, '=');
}

static void ajustar_larguras(RelatorioConfig *formatacao, Lista_Medicamentos *lista)
{
    int i;

    for(i = 0; i < formatacao->qtd_colunas; i++){
        // Começa com o tamanho do próprio título da coluna como base mínima
        int maior_tamanho = strlen(formatacao->colunas[i].nome_campo);

        Medicamento *atual = lista->inicio;

        // Varre todos os nós da lista para essa coluna específica
        while(atual != NULL){
            int tam_atual = 0;

            // Descobre qual campo medir com base no índice da coluna (i)
            switch(i) {
                case 0: // Coluna 0: Código
                    tam_atual = strlen(atual->cod_medic);
                    break;
                case 1: // Coluna 1: Nome
                    tam_atual = strlen(atual->nome);
                    break;
                case 2: // Coluna 2: Quantidade
                    tam_atual = strlen(atual->qtd_estoque);
                    break;
                case 3: // Coluna 3: Validade
                    tam_atual = strlen(atual->validade);
                    break;
                case 4: // Coluna 4: Preço
                    tam_atual = strlen(atual->preco);
                    break;
            }

            // Atualiza se achar um dado maior
            if(tam_atual > maior_tamanho){
                maior_tamanho = tam_atual;
            }
            atual = atual->prox;
        }

        // Define a largura final da coluna somando um padding de segurança de 2 espaços.
        formatacao->colunas[i].largura = maior_tamanho + 2;
    }
}

void inicializar_medicamentos(Lista_Medicamentos *lista){
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

void registrar_medicamentos(Lista_Medicamentos *lista)
{
    FILE *arquivo_remedios;
    arquivo_remedios = fopen("arquivos_txt/medicamentos.txt", "r");
    if(arquivo_remedios == NULL){
        perror("Erro ao abrir o arquivo");
        return;
    }
    
    char linha[256];

    // Consumir cabecalho do arquivo .txt
    fgets(linha, sizeof(linha), arquivo_remedios);

    while(fgets(linha, sizeof(linha), arquivo_remedios) != NULL)
    {
        // Remove a quebra de linha 
        linha[strcspn(linha, "\r\n")] = '\0';

        char cod_medic[15], nome[30], qtd_estoque[20];
        char validade[11], preco[10];

        sscanf(linha, "%[^;];%[^;];%[^;];%[^;];%[^;]", cod_medic, nome, qtd_estoque, validade, preco);
        
        Medicamento *novo = (Medicamento*) malloc(sizeof(Medicamento));

        strcpy(novo->cod_medic, cod_medic);
        strcpy(novo->nome, nome);
        strcpy(novo->qtd_estoque, qtd_estoque);
        strcpy(novo->validade, validade);
        strcpy(novo->preco, preco);
        novo->prox = NULL;

        if(lista->inicio == NULL){
            lista->inicio = novo;
            lista->fim = novo;
            lista->tamanho++;
        }
        else{
            lista->fim->prox = novo;
            lista->fim = novo;
            lista->tamanho++;
        }
    }
    fclose(arquivo_remedios);
}

void liberar_medicamentos(Lista_Medicamentos *lista){
    Medicamento *atual = lista->inicio;

    while(atual != NULL){
        Medicamento *temp = atual;
        atual = atual->prox;
        free(temp);
        temp = NULL;
    }
}