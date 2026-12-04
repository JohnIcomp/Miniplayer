# Contratos dos TADs — M01 a M08

## M01 — TAD Música

### 1. musica_criar

- **Nome e assinatura:** `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao);`
- **Pré-condições:** `titulo` e `artista` não podem ser `NULL`. `id` e `duracao` são apenas valores inteiros.
- **Pós-condições:** devolve uma música com o ID, o título, o artista e a duração informados. Título e artista são copiados para memória própria da música, então mudar as strings originais depois não afeta os dados guardados.
- **Retorno:** o ponteiro para a música criada, ou `NULL` se algum argumento obrigatório for inválido ou se faltar memória.
- **Memória:** a função aloca a estrutura e as strings, e libera o que já tiver alocado se algo falhar no meio. Quem recebe a música é responsável por destruí-la com `musica_destruir`.
- **Invariantes:** os campos da música correspondem aos valores recebidos, e as strings são independentes das originais.
- **Testes:** `tests/test_musica.c` — criação, conferência dos campos, independência das strings, título `NULL` e destruição.

### 2. musica_destruir

- **Nome e assinatura:** `void musica_destruir(void *carga);`
- **Pré-condições:** `carga` é `NULL` ou aponta para uma `t_musica` válida que ainda não foi destruída. O parâmetro é `void *` para que a função possa ser usada como callback destrutor da lista.
- **Pós-condições:** libera o título, o artista e a própria estrutura.
- **Retorno:** nenhum. Se receber `NULL`, não faz nada.
- **Memória:** quem libera tudo é a própria função.
- **Invariantes:** nenhum recurso alocado por `musica_criar` fica para trás.
- **Testes:** `tests/test_musica.c` — destruição de uma música válida e chamada com `NULL`.

---

## M02 — TAD Lista Simplesmente Encadeada (LSE)

### 3. lse_criar

- **Nome e assinatura:** `t_lse *lse_criar(void);`
- **Pré-condições:** nenhuma.
- **Pós-condições:** cria uma lista vazia, com `inicio = NULL`, `fim = NULL` e `tamanho = 0`.
- **Retorno:** o endereço da lista, ou `NULL` se a alocação falhar.
- **Memória:** a função aloca a lista; liberá-la é papel de `lse_destruir`.
- **Invariantes:** uma lista recém-criada tem tamanho zero, início e fim nulos e nenhum nó.
- **Testes:** `missoes/M02/TESTE_INCREMENTAL_M02.c` — criação da lista e estado inicial.

### 4. lse_tamanho

- **Nome e assinatura:** `int lse_tamanho(const t_lse *lista);`
- **Pré-condições:** `lista` não pode ser `NULL`. Passar `NULL` é tratado como erro de uso e o programa aborta por `assert`.
- **Pós-condições:** só consulta; a lista não é modificada.
- **Retorno:** o número de nós da lista.
- **Memória:** não aloca nem libera nada.
- **Invariantes:** o valor devolvido é o campo `tamanho`, que sempre coincide com o número de nós alcançáveis.
- **Testes:** `missoes/M02/TESTE_INCREMENTAL_M02.c` — tamanho inicial igual a zero.

### 5. lse_primeiro

- **Nome e assinatura:** `void *lse_primeiro(const t_lse *lista);`
- **Pré-condições:** nenhuma; aceita `NULL`.
- **Pós-condições:** devolve a carga do primeiro nó sem removê-la e sem alterar a lista.
- **Retorno:** a carga do primeiro nó. Devolve `NULL` quando a lista é `NULL`, está vazia ou quando a primeira carga é `NULL`; para diferenciar esses casos, usa-se `lse_tamanho`.
- **Memória:** não aloca nem libera. A carga continua sendo de quem a inseriu.
- **Invariantes:** `inicio`, `fim`, `tamanho` e os encadeamentos permanecem iguais.
- **Testes:** `missoes/M02/TESTE_INCREMENTAL_M02.c` — primeiro elemento de uma lista vazia é `NULL`.

### 6. lse_destruir

- **Nome e assinatura:** `void lse_destruir(t_lse *lista, t_lse_destruir_carga destruir_carga);`
- **Pré-condições:** `lista` é `NULL` ou uma lista criada por `lse_criar`. O callback é opcional.
- **Pós-condições:** percorre os nós; para cada um, chama o callback com a carga (se ele foi fornecido) e libera o nó. No fim, libera a própria lista, que deixa de ser válida.
- **Retorno:** nenhum. Com `lista == NULL`, não faz nada.
- **Memória:** a função libera nós e lista. As cargas só são liberadas quando há callback; sem ele, continuam pertencendo a quem as criou.
- **Invariantes:** nenhum nó da lista fica alocado depois da chamada. O próximo nó é guardado antes de cada `free`.
- **Testes:** `missoes/M02/TESTE_INCREMENTAL_M02.c` — lista vazia; `missoes/M03/test_m03.c` — destruição com callback.

---

## M03 — Inserção no início e percurso

### 7. lse_inserir_inicio

- **Nome e assinatura:** `int lse_inserir_inicio(t_lse *lista, void *carga);`
- **Pré-condições:** nenhuma sobre `lista` (se for `NULL`, a função falha). A carga pode ser `NULL`: por decisão da M03, um nó pode existir sem carga.
- **Pós-condições:** cria um nó com a carga, liga-o ao antigo primeiro, atualiza `inicio` (e `fim`, se a lista estava vazia) e soma um ao `tamanho`. Se algo falhar, a lista fica como estava.
- **Retorno:** `1` em sucesso; `0` se a lista for `NULL` ou se faltar memória.
- **Memória:** a função aloca o nó (por meio de `criar_elem_lse`), sem copiar a carga. O nó será liberado por uma remoção ou por `lse_destruir`.
- **Invariantes:** o novo nó passa a ser o primeiro, `tamanho` cresce em um, e o número de nós alcançáveis continua igual a `tamanho`.
- **Testes:** `missoes/M03/test_m03.c` — inserção e encadeamento; `tests/test_lse.c` — inserção de dois elementos e remoção em seguida.

### 8. lse_percorrer

- **Nome e assinatura:** `void lse_percorrer(const t_lse *lista, t_lse_visitar visitar);`
- **Pré-condições:** nenhuma (aceita `NULL`); o callback não deve inserir nem remover elementos durante o percurso.
- **Pós-condições:** chama `visitar(carga)` uma vez por nó, do início ao fim. Não altera a lista.
- **Retorno:** nenhum. Com lista `NULL`, `visitar` `NULL` ou lista vazia, não faz nada.
- **Memória:** não aloca nem libera; as cargas continuam sendo de quem as inseriu.
- **Invariantes:** `inicio`, `fim`, `tamanho` e encadeamento inalterados.
- **Testes:** `missoes/M03/test_m03.c`, `missoes/M04/test_m04.c` (função `conferir`).

---

## M04 — Inserção no fim, busca e remoção

Nas funções de busca e remoção, o comparador `t_lse_comparador` tem a forma `int comparar(const void *carga, const void *chave)` e devolve `0` quando a carga corresponde à chave. A lista sempre o chama como `comparar(carga, chave)`.

### 9. lse_inserir_fim

- **Nome e assinatura:** `int lse_inserir_fim(t_lse *lista, void *carga);`
- **Pré-condições:** nenhuma sobre `lista` (lista `NULL` devolve `0`; não há mais `assert`). A carga pode ser `NULL`.
- **Pós-condições:** cria um nó e o liga depois do último. Em lista vazia, o novo nó vira o primeiro e o último. O `tamanho` aumenta em um. Depois da M08 a operação é O(1), pois usa o ponteiro `fim`.
- **Retorno:** `1` em sucesso; `0` se `lista` for `NULL` ou se faltar memória, com a lista intacta.
- **Memória:** aloca o nó, sem copiar a carga. O nó é liberado por uma remoção ou por `lse_destruir`.
- **Invariantes:** a ordem dos elementos que já estavam na lista é mantida e o último nó (`fim`) aponta para `NULL`.
- **Testes:** `missoes/M04/test_m04.c` — lista vazia e não vazia, ordem e tamanho.

### 10. lse_buscar

- **Nome e assinatura:** `void *lse_buscar(const t_lse *lista, const void *chave, t_lse_comparador comparar);`
- **Pré-condições:** nenhuma sobre `lista` ou `comparar` (lista `NULL` ou comparador `NULL` devolvem `NULL`); a chave deve ser compatível com o comparador.
- **Pós-condições:** percorre a lista e devolve a primeira carga para a qual `comparar(carga, chave) == 0`. Não altera a lista.
- **Retorno:** a carga encontrada, ou `NULL` se nenhuma corresponder ou se os argumentos forem inválidos.
- **Memória:** não aloca nem libera. Devolve só uma referência, sem passar a propriedade.
- **Invariantes:** nós, tamanho, início, fim e ordem ficam inalterados.
- **Testes:** `missoes/M04/test_m04.c` — primeiro, intermediário e último elemento, chave inexistente e registros genéricos.

### 11. lse_remover

- **Nome e assinatura:** `void *lse_remover(t_lse *lista, const void *chave, t_lse_comparador comparar);`
- **Pré-condições:** nenhuma sobre `lista` ou `comparar` (lista `NULL` ou comparador `NULL` devolvem `NULL`); a chave deve ser compatível com o comparador. Convém não usar cargas `NULL` nesses cenários, porque `NULL` também significa "não encontrado".
- **Pós-condições:** remove só a primeira ocorrência da chave: religa o nó anterior (ou o `inicio`) ao seguinte, atualiza `fim` quando remove o último nó (virando `NULL` se esvaziar), libera o nó e subtrai um do `tamanho`.
- **Retorno:** a carga removida, ou `NULL` se a chave não existir ou os argumentos forem inválidos (lista inalterada).
- **Memória:** libera apenas o nó. A carga passa a ser responsabilidade de quem chamou.
- **Invariantes:** encadeamento válido, `tamanho` reduzido em um e ordem relativa dos demais mantida.
- **Testes:** `missoes/M04/test_m04.c` — início, meio e fim, chave inexistente, elemento único e chaves duplicadas.

### 12. lse_remover_inicio

- **Nome e assinatura:** `void *lse_remover_inicio(t_lse *lista);`
- **Pré-condições:** nenhuma sobre `lista` (lista `NULL` devolve `NULL`).
- **Pós-condições:** remove o primeiro nó, atualiza `inicio`, atualiza `fim` (vira `NULL` ao esvaziar a lista), subtrai um do `tamanho` e libera o nó.
- **Retorno:** a carga do nó removido; `NULL` se a lista for `NULL`, estiver vazia ou se a carga removida for `NULL`.
- **Memória:** libera só o nó; a carga fica com quem chamou.
- **Invariantes:** o novo início é o antigo segundo nó. Ao remover o último elemento, `inicio` e `fim` viram `NULL` e `tamanho` vira zero.
- **Testes:** `missoes/M04/test_m04.c` — lista vazia, elemento único e remoções seguidas; `tests/test_lse.c` — remoções do início.

---

## M05 — Inserção ordenada

### 13. lse_inserir_ordenado

- **Nome e assinatura:** `int lse_inserir_ordenado(t_lse *lista, void *carga, t_lse_comparador comparar);`
- **Pré-condições:** a lista já está ordenada pelo mesmo critério. Lista ou comparador `NULL` fazem a função devolver `0`.
- **Pós-condições:** o nó é ligado antes do primeiro elemento maior que a nova carga e depois dos iguais (empate estável). O comparador é chamado como `comparar(carga_existente, carga_nova)`. `tamanho` aumenta em um e `inicio` e `fim` são atualizados quando necessário.
- **Retorno:** `1` em sucesso; `0` para argumentos inválidos ou falta de memória, sem alterar a lista.
- **Memória:** aloca só o nó; a carga não é copiada.
- **Invariantes:** lista ordenada, `fim->prox == NULL`, nós alcançáveis iguais a `tamanho`.
- **Complexidade:** O(n) no tempo, O(1) de espaço extra.
- **Testes:** `missoes/M05/test_m05.c`.

---

## M06 — TAD Pilha

Todas as funções da pilha verificam se a pilha é `NULL` antes de delegar à lista. A pilha não copia cargas.

### 14. pilha_criar
- **Nome e assinatura:** `t_pilha *pilha_criar(void);`
- **Comportamento:** aloca a pilha e uma lista vazia (`lse_criar`); devolve `NULL` em falha e libera o que já alocou. O chamador libera com `pilha_destruir`.

### 15. pilha_empilhar
- **Nome e assinatura:** `int pilha_empilhar(t_pilha *p, void *carga);`
- **Comportamento:** delega a `lse_inserir_inicio`; devolve `1` em sucesso e `0` em falha ou pilha `NULL`, sem alterar a pilha em falha. Usar cargas não `NULL`. Complexidade: O(1).

### 16. pilha_desempilhar
- **Nome e assinatura:** `void *pilha_desempilhar(t_pilha *p);`
- **Comportamento:** delega a `lse_remover_inicio`; devolve a carga do topo sem liberá-la, ou `NULL` se vazia ou inválida. Complexidade: O(1).

### 17. pilha_topo
- **Nome e assinatura:** `void *pilha_topo(const t_pilha *p);`
- **Comportamento:** delega a `lse_primeiro`; consulta sem remover; devolve `NULL` se vazia ou inválida. Complexidade: O(1).

### 18. pilha_destruir
- **Nome e assinatura:** `void pilha_destruir(t_pilha *p, void (*destruir_carga)(void *));`
- **Comportamento:** delega a `lse_destruir` repassando o callback (opcional) e libera a pilha; `NULL` não faz nada. Complexidade: O(n).
- **Testes da M06:** `missoes/M06/test_m06.c`, `tests/test_pilha.c`, `tests/test_pilha_intercalado.c`.

---

## M07 — TAD Player

O player guarda referências para as músicas e nunca as libera; usa duas pilhas (`historico` e `avanco`) e nunca empilha `NULL`.

### 19. player_criar
- **Nome e assinatura:** `t_player *player_criar(void);`
- **Comportamento:** cria o player sem música atual e com as duas pilhas vazias; devolve `NULL` em falha, liberando o que já foi alocado.

### 20. player_reproduzir
- **Nome e assinatura:** `int player_reproduzir(t_player *p, t_musica *m);`
- **Comportamento:** devolve `0` para player ou música `NULL`. Se `m` já é a atual, devolve `1` sem alterar nada. Senão, empilha a atual no histórico (se existir), torna `m` a atual e esvazia o avanço (O(k), onde k é o tamanho do avanço). Se empilhar falhar, o estado não muda.

### 21. player_anterior
- **Nome e assinatura:** `int player_anterior(t_player *p);`
- **Comportamento:** histórico vazio ou player inválido devolve `0` sem alterar. Senão, consulta o topo do histórico, empilha a atual no avanço e só então remove do histórico e troca a atual; devolve `1`. Complexidade: O(1).

### 22. player_avancar
- **Nome e assinatura:** `int player_avancar(t_player *p);`
- **Comportamento:** simétrica à `player_anterior`, com o avanço como origem e o histórico como destino. Complexidade: O(1).

### 23. player_atual
- **Nome e assinatura:** `t_musica *player_atual(const t_player *p);`
- **Comportamento:** devolve a música atual, ou `NULL` se não houver ou o player for `NULL`.

### 24. player_destruir
- **Nome e assinatura:** `void player_destruir(t_player *p);`
- **Comportamento:** libera as duas pilhas (callback `NULL`) e o player, nunca as músicas; aceita `NULL`.
- **Testes da M07:** `missoes/M07/test_m07.c`, `tests/test_player_proprio.c`.

---

## M08 — TAD Fila

A fila não copia cargas e verifica se é `NULL` antes de delegar.

### 25. fila_criar
- **Nome e assinatura:** `t_fila *fila_criar(void);`
- **Comportamento:** aloca a fila e uma lista vazia; devolve `NULL` em falha, liberando o que já alocou.

### 26. fila_enfileirar
- **Nome e assinatura:** `int fila_enfileirar(t_fila *f, void *carga);`
- **Comportamento:** delega a `lse_inserir_fim`; devolve `1` em sucesso, `0` em falha ou fila `NULL`. Complexidade: O(1) após a M08 (era O(n)).

### 27. fila_desenfileirar
- **Nome e assinatura:** `void *fila_desenfileirar(t_fila *f);`
- **Comportamento:** delega a `lse_remover_inicio`; devolve a carga sem liberá-la, ou `NULL` se vazia ou inválida. Complexidade: O(1).

### 28. fila_frente
- **Nome e assinatura:** `void *fila_frente(const t_fila *f);`
- **Comportamento:** delega a `lse_primeiro`; consulta sem remover; devolve `NULL` se vazia ou inválida. Complexidade: O(1).

### 29. fila_destruir
- **Nome e assinatura:** `void fila_destruir(t_fila *f, void (*destruir_carga)(void *));`
- **Comportamento:** delega a `lse_destruir` com o callback opcional e libera a fila; `NULL` não faz nada. Complexidade: O(n).
- **Testes da M08:** `missoes/M08/test_m08.c`, `tests/test_fila.c`.

## M09 — Player com fila de próximas músicas

O player guarda a fila como referências; as músicas continuam sendo da biblioteca.

### 30. player_enfileirar
- **Assinatura:** `int player_enfileirar(t_player *p, t_musica *m);`
- **Pré-condições:** `p` e `m` diferentes de `NULL`.
- **Pós-condições:** a música vai para o final da fila de próximas (`fila_enfileirar`).
- **Retorno:** `1` em sucesso; `0` para `p` ou `m` `NULL` ou falha de alocação, sem alterar a fila.
- **Memória:** aloca só um nó; a música não é copiada.
- **Invariantes:** ordem FIFO preservada; a música atual, o histórico e o avanço não mudam. O(1).
- **Testes:** `missoes/M09/test_m09.c`.

### 31. player_proxima
- **Assinatura:** `t_musica *player_proxima(const t_player *p);`
- **Pré-condições:** nenhuma (aceita `NULL`).
- **Pós-condições:** consulta a frente da fila sem retirá-la.
- **Retorno:** a próxima música; `NULL` se a fila estiver vazia ou `p` for `NULL`.
- **Memória:** nenhuma.
- **Invariantes:** o player não é alterado. O(1).
- **Testes:** `missoes/M09/test_m09.c`.

### 32. player_proximo
- **Assinatura:** `int player_proximo(t_player *p);`
- **Pré-condições:** `p != NULL`.
- **Pós-condições:** reproduz a música da frente da fila com `player_reproduzir` (a atual vai para o histórico e o avanço é esvaziado) e só então a retira da fila.
- **Retorno:** `1` se avançou na fila; `0` com fila vazia, `p` `NULL` ou falha ao reproduzir, sem alterar a fila.
- **Memória:** só nós das estruturas; as músicas não são copiadas nem liberadas.
- **Invariantes:** a fila só perde a frente depois de a reprodução dar certo. O(k), com k o tamanho do avanço.
- **Testes:** `missoes/M09/test_m09.c`.

---

## Invariantes da LSE
- `tamanho >= 0`.
- Lista vazia: `inicio == NULL`, `fim == NULL` e `tamanho == 0`.
- Lista não vazia: `fim` aponta para o último nó e `fim->prox == NULL`; com um só nó, `inicio == fim`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

