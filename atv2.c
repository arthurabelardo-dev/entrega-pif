#include <stdio.h>

void aplicar_desconto(float *preco, float percentual) {
    *preco = *preco - (*preco * percentual / 100.0f);
}

int main() {
    float preco = 100.0f;

    printf("Preco original: %.2f\n", preco);

    aplicar_desconto(&preco, 10.0f);

    printf("Preco apos desconto: %.2f\n", preco);

    return 0;
}