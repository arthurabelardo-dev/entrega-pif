#include <stdio.h>

int main() {
    float preco = 100.0f;
    float *ptrPreco = &preco;

    // Aumento de 10% através do ponteiro
    *ptrPreco = *ptrPreco * 1.10f;

    printf("Preco apos aumento de 10%%: %.2f\n", preco);

    return 0;
}