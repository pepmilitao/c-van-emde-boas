#include <stdio.h>
#include <stdlib.h>
#include "veb.h"

int main() {
    int exp = 30;
    printf("Criando árvore vEB com universo 2^%d...\n", exp);
    vEB* V = cria_veb(1 << exp); // universo de 0 a 65535

    // Inserções conforme desejado
    int valores[] = {102, 268, 322, 14756, 456, 728, 152, 0, 65535};
    int n = sizeof(valores) / sizeof(valores[0]);

    printf("Inserindo valores...\n");
    for (int i = 0; i < n; ++i) {
        insercao_veb(V, valores[i]);
        printf("Inserido: %d\n", valores[i]);
    }

    printf("\n--- Impressão da árvore ---\n");
    imprecao_veb(V);

    printf("\n--- Testes de sucessor ---\n");
    for (int i = 0; i < n; ++i) {
        int s = sucessor(V, valores[i]);
        printf("Sucessor de %d: %d\n", valores[i], s);
    }

    printf("\n--- Testes de predecessor ---\n");
    for (int i = 0; i < n; ++i) {
        int p = predecessor(V, valores[i]);
        printf("Predecessor de %d: %d\n", valores[i], p);
    }

    printf("\n--- Testando deleção ---\n");
    for (int i = 0; i < n; ++i) {
        printf("Removendo: %d\n", valores[i]);
        delecao_item_veb(V, valores[i]);
        imprecao_veb(V);
    }

    printf("\nLiberando memória...\n");
    libera_veb(V);

    return 0;
}
