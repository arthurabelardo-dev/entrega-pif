#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTAS 50
#define ARQUIVO_DADOS "contas.dat"

typedef struct {
    char titular[50];
    double saldo;
    int ativo;
} Conta;

Conta contas[MAX_CONTAS];

void menu();
void cadastrar();
void listar();
void editar();
void remover();
void pesquisar();
void salvar_dados();
void carregar_dados();

int main(void) {
    carregar_dados();
    menu();
    salvar_dados();
    return 0;
}

void menu() {
    int op;

    do {
        system("cls");

        printf("\n1 - Cadastrar conta\n2 - Remover conta\n");
        printf("3 - Editar saldo\n4 - Pesquisar conta\n");
        printf("5 - Listar contas\n0 - SAIR\n");
        scanf("%d%*c", &op);

        switch(op) {
            case 1:
                cadastrar();
                break;
            case 2:
                remover();
                break;
            case 3:
                editar();
                break;
            case 4:
                pesquisar();
                break;
            case 5:
                listar();
                getchar();
                break;
            default:
                break;
        }

    } while(op != 0);
}

void cadastrar() {
    char titular[50];
    double saldo;
    int op;

    do {
        system("cls");

        printf("\nTitular: ");
        fgets(titular, sizeof(titular), stdin);

        printf("\nSaldo inicial: ");
        scanf("%lf%*c", &saldo);

        for (int i = 0; i < MAX_CONTAS; ++i) {
            if (contas[i].ativo == 0) {
                strcpy(contas[i].titular, titular);
                contas[i].saldo = saldo;
                contas[i].ativo = 1;
                break;
            }
        }

        printf("\n1 - Continuar \n0 - Sair \n");
        scanf("%d%*c", &op);
    } while (op != 0);
}

void listar() {
    system("cls");
    printf("\nLISTA DE CONTAS\n");

    for (int i = 0; i < MAX_CONTAS; ++i) {
        if (contas[i].ativo == 1) {
            printf("\nTitular: %s", contas[i].titular);
            printf("Saldo: R$ %.2lf\n", contas[i].saldo);
            printf("Numero da conta: %d", i + 1);
            printf("\n--------------------\n");
        }
    }
}

void remover() {
    int numero;
    listar();
    printf("\nDigite o numero da conta que deseja remover: ");
    scanf("%d%*c", &numero);

    --numero;
    contas[numero].ativo = 0;
    printf("Conta removida");
    getchar();
}

void editar() {
    int numero;
    double novo_saldo;

    system("cls");
    listar();
    printf("\nDigite o numero da conta para editar: ");
    scanf("%d%*c", &numero);

    --numero;

    if (contas[numero].ativo == 1) {
        printf("Titular: %s", contas[numero].titular);
        printf("Saldo atual: R$ %.2lf\n", contas[numero].saldo);
        printf("Novo saldo: ");
        scanf("%lf%*c", &novo_saldo);
        contas[numero].saldo = novo_saldo;
        printf("Saldo atualizado");
    } else {
        printf("Conta nao encontrada!");
    }

    getchar();
}

void pesquisar() {
    char titular[50];
    printf("Pesquise o titular: ");
    fgets(titular, sizeof(titular), stdin);

    for (int i = 0; i < MAX_CONTAS; i++) {
        if (contas[i].ativo == 1 && strcmp(contas[i].titular, titular) == 0) {
            printf("\nTitular: %s", contas[i].titular);
            printf("Saldo: R$ %.2lf\n", contas[i].saldo);
            printf("Numero da conta: %d", i + 1);
            printf("\n--------------------\n");
        }
    }

    getchar();
}

void salvar_dados() {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "wb");
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para escrita!\n");
        return;
    }

    for (int i = 0; i < MAX_CONTAS; i++) {
        fwrite(&contas[i], sizeof(Conta), 1, arquivo);
    }

    fclose(arquivo);
}

void carregar_dados() {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "rb");
    if (arquivo == NULL) {
        return;
    }

    rewind(arquivo);
    for (int i = 0; i < MAX_CONTAS; i++) {
        fread(&contas[i], sizeof(Conta), 1, arquivo);
    }

    fclose(arquivo);
}
