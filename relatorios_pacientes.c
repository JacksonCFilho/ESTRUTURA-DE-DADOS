#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "relatorios_pacientes.h"
#include "relatorios_medicos.h"
#include "relatorios_remedios.h"

void gerar_relatorio_atend(FILE *relatorio, RelatorioConfig *formatacao, Lista_Atendimentos *lista);
static void ajustar_larguras(RelatorioConfig *formatacao, Lista_Atendimentos *lista);
void buscar_nomes_componentes(Lista_Atendimentos *atendimentos, Lista_Pacientes *pacientes, Lista_Medicos *medicos, Lista_Medicamentos *remedios);
char* buscar_medico_por_crm(Lista_Medicos *medicos, const char *crm_procurado);
char* buscar_remedio_por_crm(Lista_Medicamentos *remedios, const char *cod_procurado);

void relatorio_pacientes(FILE *relatorio, RelatorioConfig *formatacao)
{
    Lista_Atendimentos atendimentos;
    Lista_Pacientes pacientes;
    Lista_Medicos medicos;
    Lista_Medicamentos remedios;
    inicializar_atendimentos(&atendimentos);
    inicializar_pacientes(&pacientes);
    inicializar_medicos(&medicos);
    inicializar_medicamentos(&remedios);

    registrar_atendimentos(&atendimentos);
    registrar_pacientes(&pacientes);
    registrar_medicos(&medicos);
    registrar_medicamentos(&remedios);

    buscar_nomes_componentes(&atendimentos, &pacientes, &medicos, &remedios);
    ajustar_larguras(formatacao, &atendimentos);

    gerar_relatorio_atend(relatorio, formatacao, &atendimentos);

    liberar_medicamentos(&remedios);
    liberar_medicos(&medicos);
    liberar_pacientes(&pacientes);
    liberar_atendimentos(&atendimentos);
}

void gerar_relatorio_atend(FILE *relatorio, RelatorioConfig *formatacao, Lista_Atendimentos *lista)
{
    formatar_relatorio(relatorio, formatacao);
    Atendimento *atual = lista->inicio;
    char alinhamento = formatacao->alinhamento;

    while(atual != NULL){
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[0].largura, atual->id_atd);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[1].largura, atual->nome_pac);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[2].largura, atual->nome_medico);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[3].largura, atual->data);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[4].largura, atual->diagnostico);
        imprimir_celula_formatada(relatorio, alinhamento, formatacao->colunas[5].largura, atual->nome_remedio);
        
        fprintf(relatorio, "|\n");

        atual = atual->prox;
    }
    
    imprimir_linha_horizontal(relatorio, formatacao->largura_total, '-');
    imprimir_linha_horizontal(relatorio, formatacao->largura_total, '=');
}

static void ajustar_larguras(RelatorioConfig *formatacao, Lista_Atendimentos *lista)
{
    int i;

    for(i = 0; i < formatacao->qtd_colunas; i++){
        // Começa com o tamanho do próprio título da coluna como base mínima
        int maior_tamanho = strlen(formatacao->colunas[i].nome_campo);

        Atendimento *atual = lista->inicio;

        // Varre todos os nós da lista para essa coluna específica
        while(atual != NULL){
            int tam_atual = 0;

            // Descobre qual campo medir com base no índice da coluna (i)
            switch(i) {
                case 0: // Coluna 0: Id do atendimento
                    tam_atual = strlen(atual->id_atd);
                    break;
                case 1: // Coluna 1: Nome do paciente
                    tam_atual = strlen(atual->nome_pac);
                    break;
                case 2: // Coluna 2: Nome do médico
                    tam_atual = strlen(atual->nome_medico);
                    break;
                case 3: // Coluna 3: Data
                    tam_atual = strlen(atual->data);
                    break;
                case 4: // Coluna 4: Diagnostico
                    tam_atual = strlen(atual->diagnostico);
                    break;
                case 5: // Coluna 5: Prescricao
                    tam_atual = strlen(atual->nome_remedio);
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

void buscar_nomes_componentes(Lista_Atendimentos *atendimentos, Lista_Pacientes *pacientes, Lista_Medicos *medicos, Lista_Medicamentos *remedios)
{
    Atendimento *atual = atendimentos->inicio;

    while(atual != NULL){
        char *nome_paciente = buscar_paciente_por_id(pacientes, atual->id_pac);
        char *nome_medico = buscar_medico_por_crm(medicos, atual->crm);
        char *nome_remedio = buscar_remedio_por_crm(remedios, atual->cod_medic);

        if(nome_paciente != NULL){
            if(strlen(nome_paciente) < sizeof(atual->nome_pac)){
                strcpy(atual->nome_pac, nome_paciente);
            }
        }
        if(nome_medico != NULL){
            if(strlen(nome_medico) < sizeof(atual->nome_medico)){
                strcpy(atual->nome_medico, nome_medico);
            }
        }
        if(nome_remedio != NULL){
            if(strlen(nome_remedio) < sizeof(atual->nome_remedio)){
                strcpy(atual->nome_remedio, nome_remedio);
            }
        }
        
        atual = atual->prox;
    }
}

void inicializar_pacientes(Lista_Pacientes *lista){
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

void registrar_pacientes(Lista_Pacientes *lista)
{
    FILE *arquivo_pacientes;
    arquivo_pacientes = fopen("arquivos_txt/pacientes.txt", "r");
    if(arquivo_pacientes == NULL){
        perror("Erro ao abrir o arquivo");
        return;
    }
    
    char linha[256];

    //Consumir cabecalho do arquivo .txt;
    fgets(linha, sizeof(linha), arquivo_pacientes);

    while(fgets(linha, sizeof(linha), arquivo_pacientes) != NULL)
    {
        //Remove a quebra de linha 
        linha[strcspn(linha, "\r\n")] = '\0';

        char id_pac[15], nome[50], idade[4], sexo[2], cpf[12], convenio[30];

        sscanf(linha, "%[^;];%[^;];%[^;];%[^;];%[^;];%[^;]", id_pac, nome, idade, sexo, cpf, convenio);
        
        Paciente *novo = (Paciente*) malloc(sizeof(Paciente));

        strcpy(novo->id_paciente, id_pac);
        strcpy(novo->nome, nome);
        strcpy(novo->idade, idade);
        strcpy(novo->sexo, sexo);
        strcpy(novo->cpf, cpf);
        strcpy(novo->convenio, convenio);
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
    fclose(arquivo_pacientes);
}

char* buscar_paciente_por_id(Lista_Pacientes *pacientes, const char *id_procurado)
{
    Paciente *atual = pacientes->inicio;

    while(atual != NULL) {
        if(strcmp(atual->id_paciente, id_procurado) == 0){
            return atual->nome;
        }
        atual = atual->prox;
    }
    return NULL; // Não encontrado
}

char* buscar_medico_por_crm(Lista_Medicos *medicos, const char *crm_procurado)
{
    Medico *atual = medicos->inicio;

    while(atual != NULL) {
        if(strcmp(atual->crm, crm_procurado) == 0){
            return atual->nome;
        }
        atual = atual->prox;
    }
    return NULL; // Não encontrado
}

char* buscar_remedio_por_crm(Lista_Medicamentos *remedios, const char *cod_procurado)
{
    Medicamento *atual = remedios->inicio;

    while(atual != NULL) {
        if(strcmp(atual->cod_medic, cod_procurado) == 0){
            return atual->nome;
        }
        atual = atual->prox;
    }
    return NULL; // Não encontrado
}


void liberar_pacientes(Lista_Pacientes *lista)
{
    Paciente *atual = lista->inicio;
    while(atual != NULL){
        Paciente *temp = atual;
        atual = atual->prox;
        free(temp);
        temp = NULL;
    }
}
