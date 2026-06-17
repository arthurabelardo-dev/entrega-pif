#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    float preco;
} Produto;

void aplicar_desconto(Produto *produto, float percentual) {
    produto->preco = produto->preco -
                     (produto->preco * percentual / 100.0f);
}

void imprimir_produtos(Produto *ptr, int quantidade) {
    int i;

    printf("\n=== LISTA DE PRODUTOS ===\n");

    for (i = 0; i < quantidade; i++) {
        printf("ID: %d | Preco: %.2f\n",
               (ptr + i)->id,
               (ptr + i)->preco);
    }
}

int main() {
    int quantidade, i;
    Produto *estoque;

    printf("Quantos produtos deseja cadastrar? ");
    scanf("%d", &quantidade);

    estoque = (Produto *) malloc(quantidade * sizeof(Produto));

    if (estoque == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    for (i = 0; i < quantidade; i++) {
        printf("\nProduto %d\n", i + 1);

        printf("ID: ");
        scanf("%d", &(estoque + i)->id);

        printf("Preco: ");
        scanf("%f", &(estoque + i)->preco);
    }

    if (quantidade > 0) {
        aplicar_desconto(estoque, 10.0f);
    }

    imprimir_produtos(estoque, quantidade);

    free(estoque);

    return 0;
}