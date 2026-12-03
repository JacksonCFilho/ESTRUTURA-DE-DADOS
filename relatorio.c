
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "relatorio_config.h"
#include "relatorios_pacientes.h"
#include "relatorios_ocupacao.h"
#include "relatorios_medicos.h"
#include "relatorios_remedios.h"

int escolha_relatorio(RelatorioConfig *formatacao);

int main()
{
    FILE* relatorio = fopen("relatorio.txt", "w");
    RelatorioConfig formatacao;
    int tipo_relatorio = escolha_relatorio(&formatacao);
    configurar_relatorio(&formatacao, tipo_relatorio);

    switch (tipo_relatorio)
    {
    case 1:
        printf("Relatorio Escolhido: Pacientes-Atendimentos.\n\n");
        relatorio_pacientes(relatorio, &formatacao);
        break;
    case 2:
        printf("Relatorio Escolhido: Ocupacao de Quartos/Leitos.\n\n");
        relatorio_ocupaçao(relatorio, &formatacao);
        break;
    case 3:
        printf("Relatorio Escolhido: Faturamento Medicos.\n\n");
        relatorio_medicos(relatorio, &formatacao);
        break;
    case 4:
        printf("Relatorio Escolhido: Medicamentos/Validade.\n\n");
        relatorio_remedios(relatorio, &formatacao);
    default:
        break;
    }

    fclose(relatorio);
    return 0;
}

int escolha_relatorio(RelatorioConfig *relatorio)
{
    int opcao;
    do {
        printf("==================================================\n");
        printf("        GERADOR DE RELATORIOS HOSPITALARES        \n");
        printf("==================================================\n");
        printf("Selecione o modelo de relatorio desejado:\n");
        printf("[1] Relatorio de Prontuario do Paciente (pacientes.txt)\n");
        printf("[2] Relatorio de Ocupacao de Quartos/Leitos (leitos.txt)\n");
        printf("[3] Relatorio de Faturamento por Medico (medicos.txt)\n");
        printf("[4] Relatorio de Estoque e Validade de Remedios (medicamentos.txt)\n");
        printf("> Opcao: ");
        scanf("%d", &opcao);
        getchar(); //limpa o buffer
        if (opcao < 1 || opcao > 4) {
            printf("Opcao invalida! Tente novamente.\n\n");
        }
    } while (opcao < 1 || opcao > 4);

    printf("Cabecalho: ");
    scanf("%d", &relatorio->tem_cabecalho);
    printf("Rodape: ");
    scanf("%d", &relatorio->tem_rodape);
    printf("Alinhamento: "); //E, C, D;
    scanf(" %c", &relatorio->alinhamento);
    return opcao;
}

// AQUI ESTAO TODAS AS FUNCOES GERAIS DE FORMATACAO.

void configurar_relatorio(RelatorioConfig *relatorio, int opcao){

    switch(opcao)
    {
        case 1:
            strcpy(relatorio->titulo, "PRONTUARIO DO PACIENTE");
            relatorio->qtd_colunas = 6;
            
            strcpy(relatorio->colunas[0].nome_campo, "ID.ATD");
            relatorio->colunas[0].largura = 0;
            strcpy(relatorio->colunas[1].nome_campo, "PACIENTE");
            relatorio->colunas[1].largura = 0;
            strcpy(relatorio->colunas[2].nome_campo, "MEDICO");
            relatorio->colunas[2].largura = 0;
            strcpy(relatorio->colunas[3].nome_campo, "DATA");
            relatorio->colunas[3].largura = 0;
            strcpy(relatorio->colunas[4].nome_campo, "DIAGNOSTICO");
            relatorio->colunas[4].largura = 0;
            strcpy(relatorio->colunas[5].nome_campo, "PRESCRICAO");
            relatorio->colunas[5].largura = 0;
            break;

        case 2:
            strcpy(relatorio->titulo, "OCUPACAO DE QUARTOS/LEITOS");
            relatorio->qtd_colunas = 5;

            strcpy(relatorio->colunas[0].nome_campo, "QUARTO");
            relatorio->colunas[0].largura = 0;
            strcpy(relatorio->colunas[1].nome_campo, "ALA");
            relatorio->colunas[1].largura = 0;
            strcpy(relatorio->colunas[2].nome_campo, "TIPO");
            relatorio->colunas[2].largura = 0;
            strcpy(relatorio->colunas[3].nome_campo, "STATUS");
            relatorio->colunas[3].largura = 0;
            strcpy(relatorio->colunas[4].nome_campo, "PACIENTE");
            relatorio->colunas[4].largura = 0;
            break;
        
        case 3:
            strcpy(relatorio->titulo, "FATURAMENTO POR MEDICO");
            relatorio->qtd_colunas = 5;

            strcpy(relatorio->colunas[0].nome_campo, "CRM");
            relatorio->colunas[0].largura = 0;
            strcpy(relatorio->colunas[1].nome_campo, "NOME");
            relatorio->colunas[1].largura = 0;
            strcpy(relatorio->colunas[2].nome_campo, "ESPECIALIDADE");
            relatorio->colunas[2].largura = 0;
            strcpy(relatorio->colunas[3].nome_campo, "VALOR_CONSULTA");
            relatorio->colunas[3].largura = 0;
            strcpy(relatorio->colunas[4].nome_campo, "FATURAMENTO");
            relatorio->colunas[4].largura = 0;
            break;
        
        case 4:
            strcpy(relatorio->titulo, "ESTOQUE DE MEDICAMENTOS");
            relatorio->qtd_colunas = 5;

            strcpy(relatorio->colunas[0].nome_campo, "COD.");
            relatorio->colunas[0].largura = 0;
            strcpy(relatorio->colunas[1].nome_campo, "DESCRICAO");
            relatorio->colunas[1].largura = 0;
            strcpy(relatorio->colunas[2].nome_campo, "QTD.");
            relatorio->colunas[2].largura = 0;
            strcpy(relatorio->colunas[3].nome_campo, "VALIDADE");
            relatorio->colunas[3].largura = 0;
            strcpy(relatorio->colunas[4].nome_campo, "PRECO");
            relatorio->colunas[4].largura = 0;
            break;

        default:
            printf("Opcao invalida!\n");
            break;
    }
}

void calcular_largura_cabecalho(RelatorioConfig *formatacao)
{
    int soma_larguras = 0;
    int n = formatacao->qtd_colunas;

    for(int i = 0; i < n; i++){
        soma_larguras += formatacao->colunas[i].largura;
    }
    
    // Cada coluna usa 3 caracteres de formatação ("| " e " ") + 1 barra final ("|")
    int largura_calculada = soma_larguras + (3 * n) + 1; 

    // GARANTIA MÍNIMA: O relatório nunca pode ser menor que o título principal ("HOSPITAL CENTRAL...") + margens
    int tamanho_minimo_titulo = 38; 

    if (largura_calculada < tamanho_minimo_titulo) {
        formatacao->largura_total = tamanho_minimo_titulo;
    } 
    else {
        formatacao->largura_total = largura_calculada;
    }
}

void imprimir_linha_horizontal(FILE *f, int largura_total, char delimitador)
{
    for(int i = 0; i < largura_total; i++){
        fputc(delimitador, f);
    }
    fprintf(f, "\n");
}

void imprimir_celula_formatada(FILE *f, char alinhamento, int largura_coluna, const char *texto){
    // Obs: A largura_coluna nao representa a largura do campo todo no .txt.
    // Corresponde ao espaco util onde o dado fica, a largura total conta com os 2 espacos do fprintf.
    int tam_texto = strlen(texto);
    
    // Trunca o texto se ele for maior que a coluna para não estourar a tabela
    char buffer[256];
    strncpy(buffer, texto, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';
    if (tam_texto > largura_coluna) {
        tam_texto = largura_coluna;
        buffer[largura_coluna] = '\0'; // Corta se passar
    }

    if (alinhamento == 'E'){
        fprintf(f, "| %-*s ", largura_coluna, buffer);
    } else if (alinhamento == 'D') {
        fprintf(f, "| %*s ", largura_coluna, buffer);
    } else if (alinhamento == 'C') {
        int espacos_esq = (largura_coluna - tam_texto) / 2;
        int espacos_dir = largura_coluna - tam_texto - espacos_esq;
        fprintf(f, "| %*s%s%*s ", espacos_esq, "", buffer, espacos_dir, "");
    }
}

void imprimir_cabecalho(FILE *f, RelatorioConfig *formatacao)
{
    int largura_total = formatacao->largura_total;
    int largura_cabecalho = largura_total - 2;
    int largura_disponivel = largura_cabecalho - 2; // Apenas desconta os espacos para nao encostar nos ||
    
    char titulo_geral[] = "HOSPITAL CENTRAL - SISTEMA DE GESTAO";
    int tam_tit_geral = strlen(titulo_geral);

    int espacos_esq = (largura_disponivel - tam_tit_geral) / 2;
    int espacos_dir = largura_disponivel - tam_tit_geral - espacos_esq;

    imprimir_linha_horizontal(f, largura_total, '=');
    fprintf(f, "| %*s%s%*s |\n", espacos_esq, "", titulo_geral, espacos_dir, "");
    imprimir_linha_horizontal(f, largura_total, '-');

    int tam_titulo = strlen(formatacao->titulo);
    espacos_esq = (largura_disponivel - tam_titulo) / 2;
    espacos_dir = largura_disponivel - tam_titulo - espacos_esq;

    fprintf(f, "| %*s%s%*s |\n", espacos_esq, "", formatacao->titulo, espacos_dir, "");
    imprimir_linha_horizontal(f, largura_total, '=');
}

void formatar_relatorio(FILE *relatorio, RelatorioConfig *formatacao)
{
    char alinhamento = formatacao->alinhamento;

    // 1. PRIMEIRO calcula a largura total com base nas colunas dimensionadas
    calcular_largura_cabecalho(formatacao);

    // 2. DEPOIS imprime o cabeçalho topo (agora com a largura exata!)
    if(formatacao->tem_cabecalho == 1){
        imprimir_cabecalho(relatorio, formatacao);
    }

    // 3. Imprime as colunas da tabela
    for(int i = 0; i < formatacao->qtd_colunas; i++) {
        int largura_col = formatacao->colunas[i].largura;
        char *texto_col = formatacao->colunas[i].nome_campo;
        int tam_texto = strlen(texto_col);

        if (alinhamento == 'E') {
            fprintf(relatorio, "| %-*s ", largura_col, texto_col);
        } else if (alinhamento == 'D') {
            fprintf(relatorio, "| %*s ", largura_col, texto_col);
        } else if (alinhamento == 'C') {
            int espacos_esq = (largura_col - tam_texto) / 2;
            int espacos_dir = largura_col - tam_texto - espacos_esq;
            fprintf(relatorio, "| %*s%s%*s ", espacos_esq, "", texto_col, espacos_dir, "");
        }
    }
    fprintf(relatorio, "|\n");
}