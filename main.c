#include <stdio.h>
#include <string.h>
#include "veb.h"

int main() {
    vEB* V = cria_veb(1UL << 32);
    char op[3];
    unsigned long key, aux;

    for(;;) {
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
            printf("SUC %lu\n%lu\n", key, aux);
        } else if (strcmp(op, "PRE") == 0) {
            scanf(" %lu", &key);
            aux = predecessor(V, key);
            printf("PRE %lu\n%lu\n", key, aux);
        } else if (strcmp(op, "IMP") == 0) {
            imprecao_veb(V);
        } else {
            break;
        }
    }
    return 0;
}
