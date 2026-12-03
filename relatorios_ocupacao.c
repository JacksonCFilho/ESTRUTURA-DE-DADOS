#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "relatorios_ocupacao.h"
#include "relatorios_pacientes.h"

static void ajustar_larguras(RelatorioConfig *formatacao, Lista_Leitos *lista);
void gerar_relatorio_ocupacao(FILE *relatorio, RelatorioConfig *formatacao, Lista_Leitos *lista);
void buscar_pacientes_leitos(Lista_Leitos *leitos, Lista_Pacientes *pacientes);

void relatorio_ocupaçao(FILE *relatorio, RelatorioConfig *formatacao)
{
    Lista_Leitos leitos;
    Lista_Pacientes pacientes;
    inicializar_leitos(&leitos);
    inicializar_pacientes(&pacientes);
    registrar_leitos(&leitos);
    registrar_pacientes(&pacientes);
    buscar_pacientes_leitos(&leitos, &pacientes);
    ajustar_larguras(formatacao, &leitos);
    gerar_relatorio_ocupacao(relatorio, formatacao, &leitos);
    liberar_pacientes(&pacientes);
    liberar_leitos(&leitos);
}

void gerar_relatorio_ocupacao(FILE *relatorio, RelatorioConfig *formatacao, Lista_Leitos *lista)
{
    formatar_relatorio(relatorio, formatacao);
    Leito *atual = lista->inicio;
    char alinhamento = formatacao->alinhamento;

    while(atual != NULL){
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[0].largura, atual->num_quarto);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[1].largura, atual->ala);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[2].largura, atual->tipo);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[3].largura, atual->status);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[4].largura, atual->nome_paciente);
        
        fprintf(relatorio, "|\n");

        atual = atual->prox;
    }
    
    imprimir_linha_horizontal(relatorio, formatacao->largura_total, '-');
    imprimir_linha_horizontal(relatorio, formatacao->largura_total, '=');
}
    

static void ajustar_larguras(RelatorioConfig *formatacao, Lista_Leitos *lista)
{
    int i;

    for(i = 0; i < formatacao->qtd_colunas; i++){
        // Começa com o tamanho do próprio título da coluna como base mínima
        int maior_tamanho = strlen(formatacao->colunas[i].nome_campo);

        Leito *atual = lista->inicio;

        // Varre todos os nós da lista para essa coluna específica
        while(atual != NULL){
            int tam_atual = 0;

            // Descobre qual campo medir com base no índice da coluna (i)
            switch(i) {
                case 0: // Coluna 0: Quarto
                    tam_atual = strlen(atual->num_quarto);
                    break;
                case 1: // Coluna 1: Ala
                    tam_atual = strlen(atual->ala);
                    break;
                case 2: // Coluna 2: Tipo
                    tam_atual = strlen(atual->tipo);
                    break;
                case 3: // Coluna 3: Status
                    tam_atual = strlen(atual->status);
                    break;
                case 4: // Coluna 4: Paciente
                    tam_atual = strlen(atual->nome_paciente);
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

void inicializar_leitos(Lista_Leitos *lista){
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

void registrar_leitos(Lista_Leitos *lista)
{
    FILE *arquivo_leitos;
    arquivo_leitos = fopen("arquivos_txt/leitos.txt", "r");
    if(arquivo_leitos == NULL){
        perror("Erro ao abrir o arquivo");
        return;
    }
    
    char linha[256];

    //Consumir cabecalho do arquivo .txt;
    fgets(linha, sizeof(linha), arquivo_leitos);

    while(fgets(linha, sizeof(linha), arquivo_leitos) != NULL)
    {
        //Remove a quebra de linha 
        linha[strcspn(linha, "\r\n")] = '\0';

        char id_leito[15], num_quarto[10], ala[20], tipo[20], status[20], id_pac[15];

        sscanf(linha, "%[^;];%[^;];%[^;];%[^;];%[^;];%[^;]", id_leito, num_quarto, ala, tipo, status, id_pac);
        
        Leito *novo = (Leito*) malloc(sizeof(Leito));

        strcpy(novo->id_leito, id_leito);
        strcpy(novo->num_quarto, num_quarto);
        strcpy(novo->ala, ala);
        strcpy(novo->tipo, tipo);
        strcpy(novo->status, status);
        strcpy(novo->id_pac, id_pac);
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
    fclose(arquivo_leitos);
}

void buscar_pacientes_leitos(Lista_Leitos *leitos, Lista_Pacientes *pacientes)
{
    Leito *atual = leitos->inicio;

    while(atual != NULL){
        char *nome_pac = buscar_paciente_por_id(pacientes, atual->id_pac);
        if(nome_pac != NULL){
            if(strlen(nome_pac) < sizeof(atual->nome_paciente)){
                strcpy(atual->nome_paciente, nome_pac);
            }
        }

        atual = atual->prox;
    }
}

void liberar_leitos(Lista_Leitos *lista)
{
    Leito *atual = lista->inicio;

    while(atual != NULL)
    {
        Leito *temp = atual;
        atual = atual->prox;
        free(temp);
        temp = NULL;
    }
}