# Van Emde Boas com tabela de dispersão

## Introdução

Esse projeto é a implementação de uma van Emde Boas,  uma estrutura recursiva capaz de realizar operações de inserção, deleção, sucessor e predecessor em tempo $O(lglg(n))$, o que é exponencialmente melhor do que outras estruturas de dados que se assemelham a árvores, como árvores binárias de busca. A implementação simples dessa estrutura requer espaço $O(u)$, sendo $u$ o universo trabalhado pela vEB, que são números inteiros de $0$ até $u - 1$. Se forem números de 32 bits, a ordem da dimensão do universo ultrapassa os 4 bilhões. Felizmente é possível implementar esse estrutura de dados utilizando tabelas de dispersão, possibilitando uma utilização de espaço da ordem da quantidade de elementos presentes na van Emde Boas.

Essa estrutura de dados foi implementada utilizando a linguagem C e foi baseada principalmente nessas 3 fontes que destaco abaixo, além do conteúdo dado nas aulas de Estruturas de Dados Avançadas:
- [Divide & Conquer: van Emde Boas Trees - Eric Demaine](https://www.youtube.com/watch?v=hmReJCupbNU&t=6s&pp=ugMICgJwdBABGAHKBRN2YW4gZW1kZSBib2FzIHRyZWVz)
- [Estruturas de Dados Avançadas: 12 Predecessor e van Emde Boas - Victor Campos](https://www.youtube.com/watch?v=q5QBydFU3GU&t=2065s&pp=ygUTdmFuIGVtZGUgYm9hcyB0cmVlcw%3D%3D "Estruturas de Dados Avançadas: 12 Predecessor e van Emde Boas")
- [van Emde Boas tree - Wikipedia](https://en.wikipedia.org/wiki/Van_Emde_Boas_tree)

## Como executar

Na pasta raiz do projeto, basta executar o comando `make build` para compilar o projeto e `make run` para executar o projeto, também há o comando `make clean` para excluir os binários pré-compilados, e `make entrada` ou `make saida` para exibir o conteúdo nos arquivos `entrada.txt` e `saida.txt`, respectivamente

## Explicações da implementação

### Tabela de dispersão

A tabela de dispersão é uma estrutura de dados que guarda valores em um array com base na sua respectiva chave, que são identificadas por meio de uma função chamada **função hash**, ela mapeia cada valor de um universo $u$ para um conjunto de $m$ elementos, sendo $m << u$.

Todo par chave-valor que será inserido em uma tabela de dispersão passa pela função hash e uma tentativa de inserção é feita. Se o espaço está disponível, então a inserção é um sucesso, caso contrário dizemos que houve uma **colisão**. Colisões podem ser resolvidas de várias formas, a maneira mais fácil (e a utilizada no projeto em questão) é com a **sondagem linear**, em que é verificado se a próxima posição está disponível para ser inserida, caso esteja, então o elemento é inserido, caso contrário, é verificado se a próxima posição está disponível e assim por diante.

Isso já ajuda, mas ainda gera um problema quando pensamos no pior caso de espaço para a van Emde Boas: e se todos os elementos estiverem ocupados? Quer dizer, como nós temos um array com espaço bem menor que o universo, não seria possível armazenar todos os elementos da vEB nele, e não é eficiente criar um array do tamanho do universo da van Emde Boas. Portanto também foi implementadas duas funções: **doubling** e  **halfing**. O doubling dobra o tamanho do array quando ele se torna 75% utilizado ou mais, já o halfing diminui o tamanho do array pela metade caso a sua utilização se torna menor ou igual a 25%. Isso garante que o tamanho do array seja em média da ordem do dobro de elementos da vEB.

### van Emde Boas

Essa estrutura de dados armazena valores inteiros distintos e possui alguns campos específicos:
- Mínimo: menor elemento da estrutura e é guardado em um local separado
- Máximo: maior elemento da estrutura e é guardado também dentro da própria estrutura
- Clusters: vetor com $\sqrt{u}$ van Emde Boas com dimensão de universo igual a $\sqrt{u}$
- Resumo: van Emde Boas com dimensão de universo igual a $\sqrt{u}$

O mínimo e o máximo são auto-explicativos, já os outros dois campos serão brevemente explicados agora. Os valores inteiros podem ser divididos entre **bits mais significativos** e **bits menos significativos** e por meio dessa diferenciação é feita uma organização preliminar da presença ou não de um dado valor dentro da estrutura de dados. Há duas funções importantes na implementação de um van Emde Boas, *high* e *low*: a primeira retorna o valor referente à metade mais à esquerda de bits, já a segunda retorna o valor referente à metade mais à direita de bits. Isso é útil pois é possível identificar, por exemplo, se um número não está presente na estrutura de dados verificando que não há entrada que começa com o *high* desse número.

A ideia é que o **resumo** informe quais são os clusters não-vazios, indicando qual é o *high* de todos os seus números, e os **clusters** guardem a informação do *low* desses números. O valor completo desejado é formado pela junção dessas duas funções.

Como dito acima, essa organização permite que operações como inserção, deleção, sucessor e predecessor sejam feitos exponencialmente mais rápido que outras opções como as árvores binárias de busca, apenas com o problema da ordem do espaço ocupado que será mitigado com a utilização de uma tabela hash.

## Geral sobre implementação

### Structs (`veb.h`)

| Struct    | Campos                                                                                             | Descrição Geral                                                                                                                                                   |
| --------- | -------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `vEBpar`  | `unsigned long estrela` e `struct vEB* estrutura`                                                  | Representa um par (estrela, estrutura), onde `estrela` é o elemento do universo e `estrutura` é a vEB correspondente.                                             |
| `vEBhash` | `vEBpar** tabela`, `unsigned long n` e `unsigned long m`                                           | Implementa uma tabela de dispersão de pares `vEBpar`, com controle de tamanho usado (`n`) e total (`m`).                                                          |
| `vEB`     | `unsigned long u`, `unsigned long* min`, `unsigned long* max`, `vEBhash* cluster` e `vEB* summary` | Representa uma árvore van Emde Boas com universo de tamanho `u`, ponteiros para mínimo e máximo, clusters armazenados via hash e um resumo para indexação rápida. |
### Funções (declaradas no `veb.h` implementadas no `veb.c`)

| Função             | Parâmetros                                               | Descrição Geral                                                       |
| ------------------ | -------------------------------------------------------- | --------------------------------------------------------------------- |
| `hash`             | `(unsigned long estrela, unsigned long m)`               | Calcula `estrela % m`, usado para indexar na tabela hash.             |
| `cria_tabela`      | `(unsigned long m)`                                      | Cria e inicializa uma `vEBhash` com `m` posições vazias.              |
| `cria_par`         | `(unsigned long estrela, vEB* estrutura)`                | Cria um par `(estrela, estrutura)` alocando memória para `vEBpar`.    |
| `doubling`         | `(vEBhash* vebH)`                                        | Dobra o tamanho da tabela e reinsere todos os elementos antigos.      |
| `halfing`          | `(vEBhash* vebH)`                                        | Reduz pela metade o tamanho da tabela, reinserindo os elementos.      |
| `insercao_hash`    | `(vEBhash* vebH, unsigned long estrela, vEB* estrutura)` | Insere um novo par na tabela com sondagem linear e realoca se cheia.  |
| `busca_hash`       | `(vEBhash* vebH, unsigned long estrela)`                 | Busca o par com a estrela dada e retorna a vEB associada.             |
| `delecao_hash`     | `(vEBhash* vebH, unsigned long estrela)`                 | Remove o par da tabela e retorna a vEB; reduz tabela se necessário.   |
| `cria_veb`         | `(unsigned long u)`                                      | Cria uma vEB com universo `u`, inicializando campos corretamente.     |
| `alto`             | `(vEB* V, unsigned long x)`                              | Retorna o índice do cluster de `x` (parte alta).                      |
| `baixo`            | `(vEB* V, unsigned long x)`                              | Retorna o índice interno do cluster (parte baixa de `x`).             |
| `indice`           | `(vEB* V, unsigned long i, unsigned long j)`             | Calcula o índice global a partir de `i` e `j`.                        |
| `membro_veb`       | `(vEB* V, unsigned long x)`                              | Verifica se `x` está presente na vEB.                                 |
| `sucessor`         | `(vEB* V, unsigned long x)`                              | Retorna o menor valor maior que `x` na vEB.                           |
| `predecessor`      | `(vEB* V, unsigned long x)`                              | Retorna o maior valor menor que `x` na vEB.                           |
| `insercao_veb`     | `(vEB* V, unsigned long x)`                              | Insere `x` na vEB, atualizando mínimo, máximo e clusters.             |
| `delecao_item_veb` | `(vEB* V, unsigned long x)`                              | Remove `x` da vEB, atualizando estrutura interna conforme necessário. |
| `imprecao_veb`     | `(vEB* V)`                                               | Imprime os elementos da vEB a partir do nível principal.              |

## Funcionamento geral do projeto

São 5 possíveis operações:
- `INC`: incluir valor
- `DEL`: deletar valor
- `SUC`: sucessor de valor
- `PRE`: predecessor de valor
- `IMP`: imprimir estrutura

Todas, exceto o `IMP`, devem der escritas juntamente com um número de $0$ até $2^{32} - 1$ e o retorno de todas estas é a própria chamada juntamente com o número dado como entrada. Se a saída do sucessor ou do predecessor for feita com sucesso, então esse número também é mostrado.

É indicado que o `entrada.txt` seja escrito seguindo essas sugestões. O repositório possui um exemplo de entrada que pode ser usada como base.

Quando não houverem mais operações a serem realizadas no arquivo de entrada, é possível simplesmente escrever `FIM` para finalizar a execução. Se isso não for inserido, o programa fecha automaticamente após 1000 iterações, esse valor pode ser alterado.

A saída é fornecida no `saida.txt`
