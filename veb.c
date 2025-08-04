#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include"veb.h"

// Tabela hash

int hash(int estrela, int m) {
    return estrela % m;
}

vEBhash* cria_tabela(int m) {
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

vEBpar* cria_par(int estrela, vEB* estrutura) {
    vEBpar* novo = malloc(sizeof(vEBpar));
    if (!novo) return NULL;
    novo->estrela = estrela;
    novo->estrutura = estrutura;
    return novo;
}

void doubling(vEBhash* vebH) {
    int old_m = vebH->m;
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
    int old_m = vebH->m;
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

void insercao_hash(vEBhash* vebH, int estrela, vEB* estrutura) {
    if (4 * vebH->n > 3 * vebH->m) {
        estrutura->u *= 2;
        doubling(vebH);
    };

    int indice = hash(estrela, vebH->m);
    for (int i = 0; i < vebH->m; ++i) {
        int t = hash(indice + i, vebH->m);
        if (vebH->tabela[t] == NULL) {
            vebH->tabela[t] = cria_par(estrela, estrutura);
            vebH->n++;
            return;
        }
    }
}

vEB* busca_hash(vEBhash* vebH, int estrela) {
    int indice = hash(estrela, vebH->m);
    for (int i = 0; i < vebH->m; ++i) {
        int t = hash(indice + i, vebH->m);
        if (vebH->tabela[t] != NULL &&
            vebH->tabela[t]->estrela == estrela)
            return vebH->tabela[t]->estrutura;
    }
    return NULL;
}

vEB* delecao_hash(vEBhash* vebH, int estrela) {
    int indice = hash(estrela, vebH->m);
    vEB* ret = NULL;
    for (int i = 0; i < vebH->m; ++i) {
        int t = hash(indice + i, vebH->m);
        if (vebH->tabela[t] != NULL &&
            vebH->tabela[t]->estrela == estrela) {

            ret = vebH->tabela[t]->estrutura;
            free(vebH->tabela[t]);
            vebH->tabela[t] = NULL;
            vebH->n--;
            break;
        }
    }

    if (4 * vebH->n < vebH->m && vebH->m > 2) {
        halfing(vebH);
        ret->u /= 2;
    }
        return ret;
}

// van Emde Boas

vEB* cria_veb(int u) {
    vEB* V = malloc(sizeof(vEB));
    if (!V) return NULL;
    V->u = u;
    V->min = V->max = -1;

    if (u <= 2) {
        V->summary = NULL;
        V->cluster = NULL;
    } else {
        int ru = (int)ceil(sqrt(u));
        V->summary = cria_veb(ru);
        V->cluster = cria_tabela(2);
    }
    return V;
}

int alto(vEB* V, int x) {
    int ru = (int)ceil(sqrt(V->u));
    return x / ru;
}

int baixo(vEB* V, int x) {
    int ru = (int)ceil(sqrt(V->u));
    return x % ru;
}

int indice(vEB* V, int x, int y) {
    int ru = (int)ceil(sqrt(V->u));
    return x * ru + y;
}

int sucessor(vEB* V, int x) {
    if (V == NULL || V->min == -1) return -1;
    if (x < V->min) return V->min;
    if (x >= V->max) return -1;

    if (V->u == 2) {
        if (x == 0 && V->max == 1) return 1;
        return -1;
    }

    int i = alto(V, x);
    int offset = baixo(V, x);

    vEB* cluster_i = (V->cluster != NULL) ? busca_hash(V->cluster, i) : NULL;

    if (cluster_i != NULL && cluster_i->max != -1 && offset < cluster_i->max) {
        int j = sucessor(cluster_i, offset);
        return indice(V, i, j);
    } else {
        if (V->summary == NULL) return -1;
        int i_succ = sucessor(V->summary, i);
        if (i_succ == -1) return -1;

        vEB* cluster_succ = busca_hash(V->cluster, i_succ);
        if (cluster_succ == NULL) return -1;

        return indice(V, i_succ, cluster_succ->min);
    }
}

int predecessor(vEB* V, int x) {
    if (V == NULL || V->min == -1) return -1;
    if (x <= V->min) return -1;
    if (x > V->max) return V->max;

    if (V->u == 2) {
        if (x == 1 && V->min == 0) return 0;
        return -1;
    }

    int i = alto(V, x);
    int offset = baixo(V, x);

    vEB* cluster_i = (V->cluster != NULL) ? busca_hash(V->cluster, i) : NULL;

    if (cluster_i != NULL && cluster_i->min != -1 && offset > cluster_i->min) {
        int j = predecessor(cluster_i, offset);
        return indice(V, i, j);
    } else {
        if (V->summary == NULL) return V->min;
        int i_pred = predecessor(V->summary, i);
        if (i_pred == -1) return V->min;

        vEB* cluster_pred = busca_hash(V->cluster, i_pred);
        if (cluster_pred == NULL) return V->min;

        return indice(V, i_pred, cluster_pred->max);
    }
}

void insercao_veb(vEB* V, int x) {
    if (V->min == -1) {
        V->min = V->max = x;
        return;
    }

    if (V->u == 2) {
        if (x < V->min) V->min = x;
        if (x > V->max) V->max = x;
        return;
    }

    if (x < V->min) {
        int temp = x;
        x = V->min;
        V->min = temp;
    }
    if (x > V->max) V->max = x;

    int i = alto(V, x);
    int offset = baixo(V, x);
    vEB* cluster_i = busca_hash(V->cluster, i);

    if (cluster_i == NULL) {
        cluster_i = cria_veb((int)ceil(sqrt(V->u)));
        insercao_hash(V->cluster, i, cluster_i);
    }

    if (cluster_i->min == -1) {
        insercao_veb(V->summary, i);
        cluster_i->min = cluster_i->max = offset;
    } else {
        insercao_veb(cluster_i, offset);
    }
}

void delecao_item_veb(vEB* V, int x) {
    if (V == NULL || V->min == -1) return;

    if (x == V->min) {
        if (V->summary == NULL || V->summary->min == -1) {
            V->min = V->max = -1;
            return;
        }
        int first_cluster = V->summary->min;
        vEB* cluster_i = busca_hash(V->cluster, first_cluster);
        x = V->min = indice(V, first_cluster, cluster_i->min);
    }

    int i = alto(V, x);
    int offset = baixo(V, x);
    vEB* cluster_i = busca_hash(V->cluster, i);
    if (cluster_i == NULL) return;

    delecao_item_veb(cluster_i, offset);

    if (cluster_i->min == -1) {
        delecao_hash(V->cluster, i);
        delecao_item_veb(V->summary, i);
    }

    if (x == V->max) {
        if (V->summary == NULL || V->summary->max == -1) {
            V->max = V->min;
        } else {
            int last_cluster = V->summary->max;
            cluster_i = busca_hash(V->cluster, last_cluster);
            V->max = indice(V, last_cluster, cluster_i->max);
        }
    }
}

void imprecao_veb(vEB* V) {
    if (V->min == -1) return;

    printf("IMP\n");
    printf("Min: %d", V->min);
    int ru = (int)ceil(sqrt(V->u));  // número real de clusters

    for (int i = 0; i < ru; i++) {
        vEB* c = busca_hash(V->cluster, i);
        if (c != NULL && c->min != -1) {
            printf(", C[%d]: %d", i, indice(V, i, c->min));
            if (c->min != c->max) printf(", %d", indice(V, i, c->max));
        }
    }
    printf("\n");
}

void libera_tabela(vEBhash* tabela) {
    if (tabela == NULL) return;

    for (int i = 0; i < tabela->m; ++i) {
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
