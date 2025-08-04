#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include"veb.h"

// Tabela hash

unsigned long hash(unsigned long estrela, unsigned long m) {
    return estrela % m;
}

vEBhash* cria_tabela(unsigned long m) {
    vEBhash* vebH = malloc(sizeof(vEBhash));
    if (!vebH) return NULL;
    vebH->n = 0;
    vebH->m = m;
    vebH->tabela = calloc(m, sizeof(vEBpar*));
    if (!vebH->tabela) {
        free(vebH);
        return NULL;
    }
    return vebH;
}

vEBpar* cria_par(unsigned long estrela, vEB* estrutura) {
    vEBpar* novo = malloc(sizeof(vEBpar));
    if (!novo) return NULL;
    novo->estrela = estrela;
    novo->estrutura = estrutura;
    return novo;
}

void doubling(vEBhash* vebH) {
    unsigned long old_m = vebH->m;
    vEBpar** antiga = vebH->tabela;

    vebH->m *= 2;
    vebH->tabela = calloc(vebH->m, sizeof(vEBpar*));
    vebH->n = 0;

    for (int i = 0; i < old_m; ++i) {
        if (antiga[i] != NULL) {
            insercao_hash(vebH, antiga[i]->estrela, antiga[i]->estrutura);
            free(antiga[i]);
        }
    }
    free(antiga);
}

void halfing(vEBhash* vebH) {
    unsigned long old_m = vebH->m;
    vEBpar** antiga = vebH->tabela;

    vebH->m /= 2;
    vebH->tabela = calloc(vebH->m, sizeof(vEBpar*));
    vebH->n = 0;

    for (int i = 0; i < old_m; ++i) {
        if (antiga[i] != NULL) {
            insercao_hash(vebH, antiga[i]->estrela, antiga[i]->estrutura);
            free(antiga[i]);
        }
    }
    free(antiga);
}

void insercao_hash(vEBhash* vebH, unsigned long estrela, vEB* estrutura) {
    if (4 * vebH->n > 3 * vebH->m) {
        estrutura->u *= 2;
        doubling(vebH);
    };

    unsigned long indice = hash(estrela, vebH->m);
    for (unsigned long i = 0; i < vebH->m; ++i) {
        unsigned long t = hash(indice + i, vebH->m);
        if (vebH->tabela[t] == NULL) {
            vebH->tabela[t] = cria_par(estrela, estrutura);
            vebH->n++;
            return;
        }
    }
}

vEB* busca_hash(vEBhash* vebH, unsigned long estrela) {
    unsigned long indice = hash(estrela, vebH->m);
    for (unsigned long i = 0; i < vebH->m; ++i) {
        unsigned long t = hash(indice + i, vebH->m);
        if (vebH->tabela[t] != NULL &&
            vebH->tabela[t]->estrela == estrela)
            return vebH->tabela[t]->estrutura;
    }
    return NULL;
}

vEB* delecao_hash(vEBhash* vebH, unsigned long estrela) {
    unsigned long indice = hash(estrela, vebH->m);
    vEB* ret = NULL;
    for (unsigned long i = 0; i < vebH->m; ++i) {
        unsigned long t = hash(indice + i, vebH->m);
        if (vebH->tabela[t] != NULL &&
            vebH->tabela[t]->estrela == estrela) {

            ret = vebH->tabela[t]->estrutura;
            free(vebH->tabela[t]);
            vebH->tabela[t] = NULL;
            vebH->n--;
            break;
        }
    }

    if (4 * vebH->n < vebH->m && vebH->m > 2) halfing(vebH);
    return ret;
}

// van Emde Boas

vEB* cria_veb(unsigned long u) {
    vEB* V = malloc(sizeof(vEB));
    if (!V) return NULL;
    V->u = u;
    V->min = V->max = NULL;
    V->summary = NULL;

    if (u <= 2) {
        V->cluster = NULL;
    } else {
        unsigned long ru = (unsigned long)ceil(sqrt(u));
        V->cluster = cria_tabela(2);
    }
    return V;
}

unsigned long alto(vEB* V, unsigned long x) {
    unsigned long ru = (unsigned long)ceil(sqrt(V->u));
    return x / ru;
}

unsigned long baixo(vEB* V, unsigned long x) {
    unsigned long ru = (unsigned long)ceil(sqrt(V->u));
    return x % ru;
}

unsigned long indice(vEB* V, unsigned long x, unsigned long y) {
    unsigned long ru = (unsigned long)ceil(sqrt(V->u));
    return x * ru + y;
}

unsigned long sucessor(vEB* V, unsigned long x) {
    if (V == NULL || V->min == NULL) return -1;
    if (x < *V->min) return *V->min;
    if (V->max == NULL | x >= *V->max) return -1;

    if (V->u == 2) {
        if (x == 0 && *V->max == 1) return 1;
        return -1;
    }

    unsigned long i = alto(V, x);
    unsigned long offset = baixo(V, x);

    vEB* cluster_i = (V->cluster != NULL) ? busca_hash(V->cluster, i) : NULL;

    if (cluster_i && cluster_i->max && offset < *cluster_i->max) {
        unsigned long j = sucessor(cluster_i, offset);
        return indice(V, i, j);
    } else {
        if (V->summary == NULL) return -1;
        unsigned long i_succ = sucessor(V->summary, i);
        if (i_succ == -1) return -1;

        vEB* cluster_succ = busca_hash(V->cluster, i_succ);
        if (cluster_succ == NULL) return -1;

        return indice(V, i_succ, *cluster_succ->min);
    }
}

unsigned long predecessor(vEB* V, unsigned long x) {
    if (V == NULL || V->min == NULL) return -1;
    if (x <= *V->min) return -1;
    if (V->max && x > *V->max) return *V->max;

    if (V->u == 2) {
        if (x == 1 && V->min == 0) return 0;
        return -1;
    }

    unsigned long i = alto(V, x);
    unsigned long offset = baixo(V, x);

    vEB* cluster_i = (V->cluster != NULL) ? busca_hash(V->cluster, i) : NULL;

    if (cluster_i && cluster_i && offset > *cluster_i->min) {
        unsigned long j = predecessor(cluster_i, offset);
        return indice(V, i, j);
    }

    if (V->summary == NULL) return *V->min;
    unsigned long i_pred = predecessor(V->summary, i);
    if (i_pred == -1) return *V->min;

    vEB* cluster_pred = busca_hash(V->cluster, i_pred);
    if (cluster_pred == NULL) return *V->min;

    return indice(V, i_pred, *cluster_pred->max);
}

void insercao_veb(vEB* V, unsigned long x) {
    if (V->min == NULL) {
        V->min = malloc(sizeof(unsigned long));
        V->max = malloc(sizeof(unsigned long));
        *V->min = *V->max = x;
        return;
    }

    if (V->u == 2) {
        if (x < *V->min) *V->min = x;
        if (x > *V->max) *V->max = x;
        return;
    }

    if (x < *V->min) {
        unsigned long temp = x;
        x = *V->min;
        *V->min = temp;
    }
    if (x > *V->max) *V->max = x;

    unsigned long i = alto(V, x);
    unsigned long offset = baixo(V, x);
    vEB* cluster_i = busca_hash(V->cluster, i);

    if (cluster_i == NULL) {
        cluster_i = cria_veb((unsigned long)ceil(sqrt(V->u)));
        insercao_hash(V->cluster, i, cluster_i);
    }

    if (cluster_i->min == NULL) {
        if (V->summary == NULL) V->summary = cria_veb((unsigned long)ceil(sqrt(V->u)));
        insercao_veb(V->summary, i);
        cluster_i->min = malloc(sizeof(unsigned long));
        cluster_i->max = malloc(sizeof(unsigned long));
        *cluster_i->min = *cluster_i->max = offset;
    } else {
        insercao_veb(cluster_i, offset);
    }
}

void delecao_item_veb(vEB* V, unsigned long x) {
    if (V == NULL || V->min == NULL) return;

    if (x == *V->min) {
        if (V->summary == NULL || V->summary->min == NULL) {
            free(V->min); free(V->max);
            V->min = V->max = NULL;
            return;
        }
        unsigned long first_cluster = *V->summary->min;
        vEB* cluster_i = busca_hash(V->cluster, first_cluster);
        unsigned long novo_min = indice(V, first_cluster, *cluster_i->min);

        *V->min = novo_min;
        x = novo_min;
    }

    unsigned long i = alto(V, x);
    unsigned long offset = baixo(V, x);
    vEB* cluster_i = busca_hash(V->cluster, i);

    if (cluster_i == NULL) return;

    delecao_item_veb(cluster_i, offset);

    if (cluster_i->min == NULL) {
        delecao_hash(V->cluster, i);
        delecao_item_veb(V->summary, i);
    }

    if (V->max && x == *V->max) {
        if (V->summary == NULL || V->summary->max == NULL) {
            free(V->max);
            V->max = malloc(sizeof(unsigned long));
            *V->max = *V->min;
        } else {
            unsigned long last_cluster = *V->summary->max;
            cluster_i = busca_hash(V->cluster, last_cluster);
            *V->max = indice(V, last_cluster, *cluster_i->max);
        }
    }
}

void imprecao_veb(vEB* V) {
    if (V->min == NULL) return;

    printf("IMP\n");
    printf("Min: %lu", *V->min);
    unsigned long ru = (unsigned long)ceil(sqrt(V->u));  // número real de clusters

    for (unsigned long i = 0; i < ru; i++) {
        vEB* c = busca_hash(V->cluster, i);
        if (c && c->min) {
            printf(", C[%lu]: %lu", i, indice(V, i, *c->min));
            if (c->min != c->max) printf(", %lu", indice(V, i, *c->max));
        }
    }
    printf("\n");
}

void libera_tabela(vEBhash* tabela) {
    if (tabela == NULL) return;

    for (unsigned long i = 0; i < tabela->m; ++i) {
        if (tabela->tabela[i] != NULL) {
            libera_veb(tabela->tabela[i]->estrutura);
            free(tabela->tabela[i]);
        }
    }
    free(tabela->tabela);
    free(tabela);
}

void libera_veb(vEB* V) {
    if (V == NULL) return;

    if (V->summary != NULL) libera_veb(V->summary);
    if (V->cluster != NULL) libera_tabela(V->cluster);
    free(V);
}
