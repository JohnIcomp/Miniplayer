# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| player | Navegação de reprodução (histórico e avanço) | musica, pilha |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (Player, Fila) → (Pilha, Lista) → LSE → t_elem interno.

## Decisões técnicas
- **Por que `void *`?**
A lista não precisa saber o que guarda. Com `void *carga`, o mesmo código de lista serve para músicas, para a pilha do histórico e para a fila de reprodução, sem duplicar encadeamento. O custo é perder a checagem de tipos do compilador: quem usa a lista precisa converter o ponteiro de volta (por exemplo, `t_musica *m = carga;`) e é responsável por saber o que colocou lá.

- **Quem é dono das cargas?**
A biblioteca é dona das músicas. A lista é dona apenas dos próprios nós (`t_elem`): ela os aloca na inserção e os libera na remoção e em `lse_destruir`. A inserção guarda o ponteiro da carga sem copiá-la. `lse_destruir(lista, NULL)` libera só nós e lista; com callback (como `musica_destruir`), libera também cada carga.

- **Como tratar referências compartilhadas?**
Fila e histórico guardam ponteiros para músicas que pertencem à biblioteca. Por isso, eles são destruídos com callback `NULL`, e só a biblioteca usa `musica_destruir`. Antes de liberar uma música, é preciso removê-la da fila e do histórico, senão sobram ponteiros inválidos ou ocorre liberação dupla.

- **Quando adicionar ponteiro `fim`?**
Adicionamos na M08, porque a fila enfileira sempre no fim. Sem `fim`, `lse_inserir_fim` percorre a lista inteira (O(n)). O custo é manter o `fim` correto em toda inserção e remoção, em especial ao remover o último nó e ao esvaziar a lista.

## Evolução dos Módulos (M03 a M08)

### M03 — Desenho do encadeamento

```text
t_lse
[ inicio | fim | tamanho = 3 ]
    |       |
    v       +--------------------+
  [C | prox] --> [B | prox] --> [A | prox] --> NULL
```

### M05 — Inserção ordenada
A inserção ordenada coloca cada elemento na posição certa em vez de ordenar depois. A ordem vem do comparador, e empates ficam na ordem de chegada.

### M06 — Pilha por composição
`struct pilha { t_lse *lista; }`. O topo é o início da lista, o que torna empilhar, desempilhar e consultar o topo O(1). A pilha só usa a interface pública da lista.

### M07 — Player
`struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; }`. As músicas pertencem à biblioteca; o player guarda apenas referências e destrói as pilhas com callback NULL. Anterior e avançar transferem a música atual entre as pilhas, consultando o topo antes de remover.

### M08 — Fila e ponteiro `fim`
`struct fila { t_lse *lista; }`, com a política FIFO (enfileirar no fim, retirar do início). O ponteiro `fim`, privado em `lse.c`, é mantido em todas as operações que mudam a lista e torna a inserção no fim O(1). O diagrama passa a ser: MiniPlayer → (Player, Fila) → (Pilha, Lista).

## M09 — Integração da fila ao player
`struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; t_fila *fila; }`. O player combina três estruturas: o histórico e o avanço (pilhas, para voltar e avançar) e a fila de próximas músicas. `player_proximo` reutiliza `player_reproduzir`, então o histórico e o avanço seguem as mesmas regras de antes. Todas as estruturas guardam referências para músicas da biblioteca e são destruídas com callback NULL.