#include <stdio.h>
#include <string.h>
#include<limits.h>
#include "veb.h"
#define MAX_ITER 1000

int main() {
    vEB* V = cria_veb(256);
    char op[3];
    unsigned long key, aux;

    for(int i = 0; i < MAX_ITER; ++i) {
        scanf("%s", op);
        if (strcmp(op, "INC") == 0) {
            scanf(" %lu", &key);
            insercao_veb(V, key);
            printf("INC %lu\n", key);
        } else if (strcmp(op, "REM") == 0) {
            scanf(" %lu", &key);
            delecao_item_veb(V, key);
            printf("REM %lu\n", key);
        } else if (strcmp(op, "SUC") == 0) {
            scanf(" %lu", &key);
            aux = sucessor(V, key);
            printf("SUC %lu\n", key);
            if (aux == 0) continue;
            printf("%lu\n", aux);
        } else if (strcmp(op, "PRE") == 0) {
            scanf(" %lu", &key);
            aux = predecessor(V, key);
            printf("PRE %lu\n", key);
            if (aux == ULONG_MAX) continue;
            printf("%lu\n", aux);
        } else if (strcmp(op, "IMP") == 0) {
            imprecao_veb(V);
        } else {
            break;
        }
    }
    return 0;
}
