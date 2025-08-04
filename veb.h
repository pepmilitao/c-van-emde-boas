typedef struct vEBpar {
    unsigned long estrela; //elemento de dentro do universo
    struct vEB* estrutura; //vEB em si
} vEBpar;

typedef struct vEBhash {
    vEBpar** tabela;
    unsigned long n; //espaço usado
    unsigned long m; //espaço total
} vEBhash;

typedef struct vEB {
    unsigned long u;
    unsigned long* min;
    unsigned long* max;
    struct vEBhash* cluster;
    struct vEB* summary;
} vEB;

// Tabela de dispersão

unsigned long hash(unsigned long estrela, unsigned long m); //função hash
vEBhash* cria_tabela(unsigned long m);
vEBpar* cria_par(unsigned long estrela, vEB* estrutura);

void doubling(vEBhash* vebH);
void halfing(vEBhash* vebH);

void insercao_hash(vEBhash* vebH, unsigned long estrela, vEB* estrutura);
vEB* busca_hash(vEBhash* vebH, unsigned long estrela);
vEB* delecao_hash(vEBhash* vebH, unsigned long estrela);

// van Emde Boas

// Criação e destruição
vEB* cria_veb(unsigned long u);

// Funções auxiliares
unsigned long alto(vEB* V, unsigned long x);
unsigned long baixo(vEB* V, unsigned long x);
unsigned long indice(vEB* V, unsigned long x, unsigned long y);

// Operações
unsigned long sucessor(vEB* V, unsigned long x);
unsigned long predecessor(vEB* V, unsigned long x);
void insercao_veb(vEB* V, unsigned long x);
void delecao_item_veb(vEB* V, unsigned long x);
void imprecao_veb(vEB* V);

void libera_tabela(vEBhash* tabela);
void libera_veb(vEB* V);
