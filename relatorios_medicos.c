#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "relatorios_medicos.h"

void gerar_relatorio_medico(FILE *relatorio, RelatorioConfig *formatacao, Lista_Medicos *lista);
void calcula_faturamento(Lista_Medicos *medicos, Lista_Atendimentos *atendimentos);
static void ajustar_larguras(RelatorioConfig *formatacao, Lista_Medicos *lista);

void relatorio_medicos(FILE *relatorio, RelatorioConfig *formatacao)
{
    Lista_Medicos medicos;
    Lista_Atendimentos atendimentos;
    inicializar_medicos(&medicos);
    inicializar_atendimentos(&atendimentos);
    registrar_medicos(&medicos);
    registrar_atendimentos(&atendimentos);
    calcula_faturamento(&medicos, &atendimentos);
    ajustar_larguras(formatacao, &medicos);
    gerar_relatorio_medico(relatorio, formatacao, &medicos);
    liberar_atendimentos(&atendimentos);
    liberar_medicos(&medicos);
}

void gerar_relatorio_medico(FILE *relatorio, RelatorioConfig *formatacao, Lista_Medicos *lista)
{
    formatar_relatorio(relatorio, formatacao);
    Medico *atual = lista->inicio;
    char alinhamento = formatacao->alinhamento;

    while(atual != NULL){
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[0].largura, atual->crm);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[1].largura, atual->nome);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[2].largura, atual->especialidade);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[3].largura, atual->valor_consulta);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[4].largura, atual->faturamento);
        
        fprintf(relatorio, "|\n");

        atual = atual->prox;
    }
    
    imprimir_linha_horizontal(relatorio, formatacao->largura_total, '-');
    imprimir_linha_horizontal(relatorio, formatacao->largura_total, '=');
}

static void ajustar_larguras(RelatorioConfig *formatacao, Lista_Medicos *lista){
    int i;

    for(i = 0; i < formatacao->qtd_colunas; i++){
        // Começa com o tamanho do próprio título da coluna como base mínima
        int maior_tamanho = strlen(formatacao->colunas[i].nome_campo);

        Medico *atual = lista->inicio;

        // Varre todos os nós da lista para essa coluna específica
        while(atual != NULL){
            int tam_atual = 0;

            // Descobre qual campo medir com base no índice da coluna (i)
            switch(i) {
                case 0:
                    tam_atual = strlen(atual->crm);
                    break;
                case 1:
                    tam_atual = strlen(atual->nome);
                    break;
                case 2:
                    tam_atual = strlen(atual->especialidade);
                    break;
                case 3:
                    tam_atual = strlen(atual->valor_consulta);
                    break;
                case 4:
                    tam_atual = strlen(atual->faturamento);
                    break;
            }

            // Atualiza se achar um dado maior
            if(tam_atual > maior_tamanho){
                maior_tamanho = tam_atual;
            }
            atual = atual->prox;
        }

        // Define a largura final da coluna somando um padding de segurança de 2 espaços.
        // O padding de 2 é só pra o dado poder se mover na formatacao, uma folga.
        formatacao->colunas[i].largura = maior_tamanho + 2;
    }
}

void calcula_faturamento(Lista_Medicos *medicos, Lista_Atendimentos *atendimentos){
    Medico *m = medicos->inicio;

    while(m != NULL){
        int qtd_atendimentos = 0;
        Atendimento *a = atendimentos->inicio;
        while(a != NULL){
            if(strcmp(a->crm, m->crm) == 0){
                qtd_atendimentos++;
            }
            a = a->prox;
        }
        float valor_consulta = atof(m->valor_consulta);
        float faturamento = qtd_atendimentos * valor_consulta;
        sprintf(m->faturamento, "%.2f", faturamento);
        m = m->prox;
    }
}

void inicializar_medicos(Lista_Medicos *lista){
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

void inicializar_atendimentos(Lista_Atendimentos *lista){
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

void registrar_medicos(Lista_Medicos *lista)
{
    FILE *arquivo_medicos;
    arquivo_medicos = fopen("arquivos_txt/medicos.txt", "r");
    if(arquivo_medicos == NULL){
        perror("Erro ao abrir o arquivo");
        return;
    }
    
    char linha[256];

    //Consumir cabecalho do arquivo .txt;
    fgets(linha, sizeof(linha), arquivo_medicos);

    while(fgets(linha, sizeof(linha), arquivo_medicos) != NULL)
    {
        //Remove a quebra de linha 
        linha[strcspn(linha, "\r\n")] = '\0';

        char crm[20], nome[50], especialidade[50], valor_consulta[10];

        sscanf(linha, "%[^;];%[^;];%[^;];%[^;]", crm, nome, especialidade, valor_consulta);
        
        Medico *novo = (Medico*) malloc(sizeof(Medico));

        strcpy(novo->crm, crm);
        strcpy(novo->nome, nome);
        strcpy(novo->especialidade, especialidade);
        strcpy(novo->valor_consulta, valor_consulta);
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
    fclose(arquivo_medicos);
}

void registrar_atendimentos(Lista_Atendimentos *lista)
{
    FILE *arquivo_atendimentos;
    arquivo_atendimentos = fopen("arquivos_txt/atendimentos.txt", "r");
    if(arquivo_atendimentos == NULL){
        perror("Erro ao abrir o arquivo");
        return;
    }
    
    char linha[256];

    //Consumir cabecalho do arquivo .txt;
    fgets(linha, sizeof(linha), arquivo_atendimentos);

    while(fgets(linha, sizeof(linha), arquivo_atendimentos) != NULL)
    {
        //Remove a quebra de linha 
        linha[strcspn(linha, "\r\n")] = '\0';

        char id_atd[15], id_pac[15], cod_medic[15];
        char crm[20], data[11], diagnostico[100];

        sscanf(linha, "%[^;];%[^;];%[^;];%[^;];%[^;];%[^;]", id_atd, id_pac, crm, data, diagnostico, cod_medic);
        
        Atendimento *novo = (Atendimento*) malloc(sizeof(Atendimento));
        strcpy(novo->id_atd, id_atd);
        strcpy(novo->id_pac, id_pac);
        strcpy(novo->crm, crm);
        strcpy(novo->data, data);
        strcpy(novo->diagnostico, diagnostico);
        strcpy(novo->cod_medic, cod_medic);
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
    fclose(arquivo_atendimentos);
}

void liberar_medicos(Lista_Medicos *lista){
    Medico *atual = lista->inicio;

    while(atual != NULL){
        Medico *temp = atual;
        atual = atual->prox;
        free(temp);
        temp = NULL;
    }
}

void liberar_atendimentos(Lista_Atendimentos *lista){
    Atendimento *atual = lista->inicio;

    while(atual != NULL){
        Atendimento *temp = atual;
        atual = atual->prox;
        free(temp);
        temp = NULL;
    }
}


