#include <stdio.h>

typedef struct {
    int id;
    float preco;
} Produto;

void aplicar_desconto(Produto *produto, float percentual) {
    produto->preco = produto->preco -
                     (produto->preco * percentual / 100.0f);
}

int main() {
    Produto produto = {1, 100.0f};

    printf("Produto ID: %d\n", produto.id);
    printf("Preco original: %.2f\n", produto.preco);

    aplicar_desconto(&produto, 10.0f);

    printf("Preco apos desconto: %.2f\n", produto.preco);

    return 0;
}