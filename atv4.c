#include <stdio.h>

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
    Produto estoque[3] = {
        {1, 100.0f},
        {2, 200.0f},
        {3, 300.0f}
    };

    aplicar_desconto(&estoque[0], 10.0f);

    imprimir_produtos(estoque, 3);

    return 0;
}