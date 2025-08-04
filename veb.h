typedef struct vEBpar {
    int estrela; //elemento de dentro do universo
    struct vEB* estrutura; //vEB em si
} vEBpar;

typedef struct vEBhash {
    vEBpar** tabela;
    int n; //espaço usado
    int m; //espaço total
} vEBhash;

typedef struct vEB {
    int u;
    int min;
    int max;
    struct vEBhash* cluster;
    struct vEB* summary;
} vEB;

// Tabela de dispersão

int hash(int estrela, int m); //função hash
vEBhash* cria_tabela(int m);
vEBpar* cria_par(int estrela, vEB* estrutura);

void doubling(vEBhash* vebH);
void halfing(vEBhash* vebH);

void insercao_hash(vEBhash* vebH, int estrela, vEB* estrutura);
vEB* busca_hash(vEBhash* vebH, int estrela);
vEB* delecao_hash(vEBhash* vebH, int estrela);

// van Emde Boas

// Criação e destruição
vEB* cria_veb(int u);

// Funções auxiliares
int alto(vEB* V, int x);
int baixo(vEB* V, int x);
int indice(vEB* V, int x, int y);

// Operações
int sucessor(vEB* V, int x);
int predecessor(vEB* V, int x);
void insercao_veb(vEB* V, int x);
void delecao_item_veb(vEB* V, int x);
void imprecao_veb(vEB* V);

void libera_tabela(vEBhash* tabela);
void libera_veb(vEB* V);
