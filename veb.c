#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<limits.h>
#include"veb.h"

// Tabela hash

unsigned long hash(unsigned long estrela, unsigned long m) {
    return estrela % m;
}

vEBhash* cria_tabela(unsigned long m) {
    vEBhash* vebH = malloc(sizeof(vEBhash));
    if (!vebH) return NULL; //erro na criação do struct da tabela
    vebH->n = 0;
    vebH->m = m;
    vebH->tabela = calloc(m, sizeof(vEBpar*)); //aloca m espaços para elementos vEBpar
    if (!vebH->tabela) { //erro na criação da tabela em si
        free(vebH);
        return NULL;
    }
    return vebH;
}

vEBpar* cria_par(unsigned long estrela, vEB* estrutura) {
    vEBpar* novo = malloc(sizeof(vEBpar));
    if (!novo) return NULL; //erro na criação do par
    novo->estrela = estrela;
    novo->estrutura = estrutura;
    return novo;
}

void doubling(vEBhash* vebH) {
    //guardo informações da tabela antiga
    unsigned long old_m = vebH->m;
    vEBpar** antiga = vebH->tabela;

    //aloco novamente a tabela com o novo tamanho
    vebH->m *= 2;
    vebH->tabela = calloc(vebH->m, sizeof(vEBpar*));
    vebH->n = 0; //inicialmente vazia

    //reinserir elementos na tabela
    for (unsigned long i = 0; i < old_m; ++i) {
        if (antiga[i] != NULL) {
            insercao_hash(vebH, antiga[i]->estrela, antiga[i]->estrutura);
            free(antiga[i]); //liberando espaço específico da memória
        }
    }
    free(antiga); //libera espaço da tabela antiga
}

//a lógica aqui é análoga à lógica do doubling
void halfing(vEBhash* vebH) {
    unsigned long old_m = vebH->m;
    vEBpar** antiga = vebH->tabela;

    vebH->m /= 2;
    vebH->tabela = calloc(vebH->m, sizeof(vEBpar*));
    vebH->n = 0;

    for (unsigned long i = 0; i < old_m; ++i) {
        if (antiga[i] != NULL) {
            insercao_hash(vebH, antiga[i]->estrela, antiga[i]->estrutura);
            free(antiga[i]);
        }
    }
    free(antiga);
}

void insercao_hash(vEBhash* vebH, unsigned long estrela, vEB* estrutura) {
    //75% da tabela ocupada, então deve ser duplicada
    if (4 * vebH->n >= 3 * vebH->m) doubling(vebH);

    unsigned long indice = hash(estrela, vebH->m);
    //busca uma posição para inserir valor novo
    for (unsigned long i = 0; i < vebH->m; ++i) {
        unsigned long t = hash(indice + i, vebH->m);
        //se não houver colisão, então elemento é inserido
        if (vebH->tabela[t] == NULL) {
            vebH->tabela[t] = cria_par(estrela, estrutura);
            vebH->n++; //mais um elemento na tabela
            return;
        }
        //se houver colisão, então busca pelo elemento à frente (sondagem linear)
    }
}

vEB* busca_hash(vEBhash* vebH, unsigned long estrela) {
    unsigned long indice = hash(estrela, vebH->m);
    //busca a partir do índice
    for (unsigned long i = 0; i < vebH->m; ++i) {
        unsigned long t = hash(indice + i, vebH->m);
        //se houver um "match", então retorna o endereço da vEB
        if (vebH->tabela[t] != NULL &&
            vebH->tabela[t]->estrela == estrela)
            return vebH->tabela[t]->estrutura;
    }
    //elemento não encontrado
    return NULL;
}

vEB* delecao_hash(vEBhash* vebH, unsigned long estrela) {
    unsigned long indice = hash(estrela, vebH->m);
    vEB* ret = NULL;
    //começa semelhante à busca
    for (unsigned long i = 0; i < vebH->m; ++i) {
        unsigned long t = hash(indice + i, vebH->m);
        if (vebH->tabela[t] != NULL &&
            vebH->tabela[t]->estrela == estrela) {

            //havendo match, o elemento deve ser removido
            ret = vebH->tabela[t]->estrutura;
            free(vebH->tabela[t]);
            vebH->tabela[t] = NULL;
            vebH->n--; //menos um elemento na tabela
            break;
        }
    }

    //25% da tabela ocupada, diminuir pela metade
    if (4 * vebH->n <= vebH->m && vebH->m > 2) halfing(vebH);
    return ret;
}

// van Emde Boas

/* Estou usando unsigned long porque
   ele é capaz de guardar valores de
   0 até 2^32 - 1, o que é o univer-
   so do problema */

vEB* cria_veb(unsigned long u) {
    //valores padrão de uma vEB sem elementos
    vEB* V = malloc(sizeof(vEB));
    if (!V) return NULL; //erro na alocação da vEB
    V->u = u;
    V->min = V->max = NULL;
    V->summary = NULL;

    if (u <= 2) { //para um universo pequeno, não preciso dividir em clusters
        V->cluster = NULL;
    } else { //para um universo grande divido em piso de sqrt(u) clusters
        V->cluster = cria_tabela(2); //crio uma tabela pequena
    }
    return V;
}

//piso de x / sqrt(u)
//retorno não será maior que sqrt(u)
unsigned long alto(vEB* V, unsigned long x) {
    unsigned long ru = (unsigned long)ceil(sqrt(V->u));
    return x / ru;
}

//x mod sqrt(u)
unsigned long baixo(vEB* V, unsigned long x) {
    unsigned long ru = (unsigned long)ceil(sqrt(V->u));
    return x % ru;
}

//i * sqrt(u) + j
unsigned long indice(vEB* V, unsigned long i, unsigned long j) {
    unsigned long ru = (unsigned long)ceil(sqrt(V->u));
    return i * ru + j;
}

int membro_veb(vEB* V, unsigned long x) {
    if (V->min == NULL) return 0;
    if (x == *V->min || (V->max != NULL && x == *V->max)) return 1;
    if (V->u == 2) return 0;
    vEB* cluster = busca_hash(V->cluster, alto(V, x));
    if (cluster == NULL) return 0;
    return membro_veb(cluster, baixo(V, x));
}

unsigned long sucessor(vEB* V, unsigned long x) {
    //vEB vazia, sem sucessor
    if (V == NULL || V->min == NULL) return 0;

    //valor menor que o mínimo, sucessor é o mínimo
    if (x < *V->min) return *V->min;

    //se não tem máximo ou x é maior que máximo, sem sucessor
    if (V->max == NULL || x >= *V->max) return 0;

    //valores podem ser 0 ou 1, se não for 1 então não há sucessor (considerando entradas positivas somente)
    if (V->u == 2) {
        if (x == 0 && *V->max == 1) return 1;
        return 0;
    }

    unsigned long i = alto(V, x);
    unsigned long offset = baixo(V, x);
    vEB* cluster_i = (V->cluster != NULL) ? busca_hash(V->cluster, i) : NULL;
    
    //se low(x) < V.cluster[i], sucessor no cluster i
    if (cluster_i && cluster_i->max && offset < *cluster_i->max) {
        unsigned long j = sucessor(cluster_i, offset);
        return indice(V, i, j);
    }

    //caso contrário, sucessor é o mínimo do próximo cluster não vazio
    if (V->summary == NULL) return 0;
    unsigned long i_succ = sucessor(V->summary, i);
    if (i_succ == 0) return 0;
    vEB* cluster_succ = busca_hash(V->cluster, i_succ);
    if (cluster_succ == NULL) return 0;

    return indice(V, i_succ, *cluster_succ->min);
}

//análoga à função sucessor
unsigned long predecessor(vEB* V, unsigned long x) {
    if (V == NULL || V->min == NULL) return ULONG_MAX;

    if (x <= *V->min) return ULONG_MAX;

    if (V->max != NULL && x > *V->max) return *V->max;

    if (V->u == 2) {
        if (x == 1 && V->min == 0) return 0;
        return ULONG_MAX;
    }

    unsigned long i = alto(V, x);
    unsigned long offset = baixo(V, x);
    vEB* cluster_i = (V->cluster != NULL) ? busca_hash(V->cluster, i) : NULL;

    if (cluster_i && cluster_i->min != NULL && offset > *cluster_i->min) {
        unsigned long j = predecessor(cluster_i, offset);
        return indice(V, i, j);
    }

    if (V->summary == NULL) return *V->min;
    unsigned long i_pred = predecessor(V->summary, i);
    if (i_pred == ULONG_MAX) return *V->min;
    vEB* cluster_pred = busca_hash(V->cluster, i_pred);
    if (cluster_pred == NULL || cluster_pred->max == NULL) return *V->min;

    return indice(V, i_pred, *cluster_pred->max);
}

void insercao_veb(vEB* V, unsigned long x) {
    //caso base 1: vEB vazia, atribui valores para vEB
    if (V->min == NULL) {
        V->min = malloc(sizeof(unsigned long));
        V->max = malloc(sizeof(unsigned long));
        *V->min = *V->max = x;
        return;
    }

    //caso base 2: vEB com menor universo possível, 0 ou 1
    if (V->u == 2) {
        if (x < *V->min) *V->min = x;
        if (x > *V->max) *V->max = x;
        return;
    }

    //valor inserido menor que o mínimo
    //inserir o antigo mínimo e considerar o novo valor o novo mínimo
    if (x < *V->min) {
        unsigned long temp = x;
        x = *V->min;
        *V->min = temp;
    }

    //valor inserido maior que o máximo, novo máximo
    if (x > *V->max) *V->max = x;
    //mas ainda tem que ser inserido na vEB

    unsigned long i = alto(V, x); //i será no máximo sqrt(u)
    unsigned long offset = baixo(V, x);
    vEB* cluster_i = busca_hash(V->cluster, i);

    //cluster i vazio, criar ele e inserir ele e seu valor correspondente (low(x)) na tabela de dispersão
    if (cluster_i == NULL) {
        cluster_i = cria_veb((unsigned long)ceil(sqrt(V->u)));
        insercao_hash(V->cluster, i, cluster_i);
    }

    //cluster i vazio, mas recém criado, seu primeiro elemento é o x e deve-se gravar isso no resumo
    if (cluster_i->min == NULL) {
        if (V->summary == NULL) V->summary = cria_veb((unsigned long)ceil(sqrt(V->u)));
        insercao_veb(V->summary, i);
    }
    insercao_veb(cluster_i, offset);
}

void delecao_item_veb(vEB* V, unsigned long x) {
    //vEB vazia, faça nada
    if (V == NULL || V->min == NULL) return;

    //valor a ser deletado é o mínimo, encontrar segundo menor
    if (x == *V->min) {
        //sem elementos no resumo, então o elemento retirado é o único da estrutura
        if (V->summary == NULL || V->summary->min == NULL) {
            free(V->min); free(V->max);
            V->min = V->max = NULL;
            return;
        }
        //há mais elementos, então o segundo menor é o menor que está na vEB
        unsigned long first_cluster = *V->summary->min;
        vEB* cluster_i = busca_hash(V->cluster, first_cluster);
        unsigned long novo_min = indice(V, first_cluster, *cluster_i->min);

        //novo mínimo atualizado, agora ele deve ser retirado da vEB
        *V->min = novo_min;
        x = novo_min;
    }

    //remover quaisquer referências do x em outros níveis da vEB
    unsigned long i = alto(V, x);
    unsigned long offset = baixo(V, x);
    vEB* cluster_i = busca_hash(V->cluster, i);
    if (cluster_i == NULL) return;
    delecao_item_veb(cluster_i, offset);

    //o elemento removido era o último do cluster i, então ele não pode mais ser mapeado pelo resumo
    if (cluster_i->min == NULL) {
        delecao_hash(V->cluster, i);
        delecao_item_veb(V->summary, i);
    }

    //elemento removido, mas ele pode ser o máximo da estrutura
    //como ele já foi removido, então basta encontrar o máximo da estrutura agora
    if (V->max && x == *V->max) {
        //o único elemento do resumo é o mínimo
        if (V->summary == NULL || V->summary->max == NULL) {
            free(V->max);
            V->max = malloc(sizeof(unsigned long));
            *V->max = *V->min;
        } else {
            //busca pelo máximo do cluster máximo do resumo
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

    vEBhash* hash = V->cluster;
    if (hash == NULL) {
        printf("\n");
        return;
    }

    for (unsigned long idx = 0; idx < hash->m; idx++) {
        vEBpar* par = hash->tabela[idx];
        if (par == NULL) continue;

        vEB* c = par->estrutura;
        unsigned long i = par->estrela; // índice do cluster

        if (c == NULL || c->min == NULL) continue;

        int printed_cluster = 0;

        for (unsigned long j = *c->min; j <= *c->max; j++) {
            if (!membro_veb(c, j)) continue;

            unsigned long val = indice(V, i, j);
            if (val == *V->min) continue;

            if (!printed_cluster) {
                printf(", C[%lu]:", i);
                printed_cluster = 1;
            }

            printf(" %lu", val);
        }
    }

    printf("\n");
}
