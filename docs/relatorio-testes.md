# Relatório de testes — MiniPlayer (M01 a M10)

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | `musica_criar` | Instanciação com ID, título, artista e duração válidos | Ponteiro válido e campos gravados corretamente | Estrutura criada com todos os valores esperados | PASSOU |
| T02 | M01 | `musica_criar` | Modificação das strings de origem depois da criação | As informações salvas precisam se manter independentes | Mudanças nas strings de origem não afetaram a música | PASSOU |
| T03 | M01 | `musica_destruir` | Liberação de música válida e passagem de `NULL` | Desalocar a memória sem provocar falhas de acesso | Liberação realizada com sucesso e argumento `NULL` tratado sem erros | PASSOU |
| T04 | M01 | `musica_criar` | Parâmetro de título nulo (`NULL`) | Devolver `NULL` evitando alocação indevida | Devolveu `NULL` como previsto | PASSOU |
| T05 | M02 | `lse_criar` | Inicialização de uma lista vazia | Devolver uma estrutura válida com zero elementos | Lista inicializada com sucesso | PASSOU |
| T06 | M02 | `lse_tamanho` | Verificação da quantidade de itens em uma lista recém-criada | Devolver zero | Devolveu zero | PASSOU |
| T07 | M02 | `lse_primeiro` | Acesso ao primeiro item de uma lista vazia | Devolver `NULL` | Devolveu `NULL` | PASSOU |
| T08 | M02 | `lse_destruir` | Liberação de uma lista vazia sem função de callback | Desalocar a lista sem tentar limpar cargas inexistentes | Liberação concluída com sucesso | PASSOU |
| T09 | M03 | `lse_inserir_inicio` | Adição de itens no início da lista | Alocar nós, ajustar `inicio` e aumentar `tamanho` | Comportamento validado em teste auxiliar separado | PASSOU (AUXILIAR) |
| T11 | M03 | `lse_destruir` | Liberação usando callback para desalocar cargas dinâmicas | Acionar o destrutor uma vez por carga e desalocar os nós | Callback acionado com sucesso; análise com sanitizers livre de falhas | PASSOU (AUXILIAR) |
| T12 | M03 | Testes originais `test_m03.c` | Rodada dos testes-base contendo `assert(1==0)` | Parar o programa ao atingir o ponto intencional de falha | Programa parado em `teste_lista_vazia`, logo na primeira sentinela | FALHA INTENCIONAL |
| T13 | M03 | Robustez da lista | Adição com lista `NULL`, cargas `NULL` e callbacks facultativos | Lidar com parâmetros inválidos sem falha de memória e aceitar carga `NULL` | Cenários validados no teste auxiliar separado | PASSOU (AUXILIAR) |
| T23 | M02–M03 | `make test_missoes` | Rodada dos testes incrementais até a M03 | Rodar as suítes configuradas na sequência estabelecida pelo Makefile | M02 foi aprovada e a rodada parou na sentinela da M03 | FALHA INTENCIONAL |
| T24 | M09 | `player_enfileirar`, `player_proxima`, `player_proximo` | player NULL, música NULL, duas filas | retornos seguros; fila de um player não afeta o outro | M09: testes aprovados. | PASSOU |
| T25 | M09 | argumentos inválidos e instâncias independentes | enfileirar, consultar próxima, avançar na fila, voltar e avançar com espaço | atual e próxima corretas após cada passo; músicas intactas após destruir | M09: testes aprovados. | PASSOU |
| T30 | M05 | `lse_inserir_ordenado` | lista vazia, início, meio e fim | lista fica ordenada, tamanho correto | | |
| T31 | M05 | `lse_inserir_ordenado` | empates com registros de música | novo elemento depois dos iguais | | |
| T32 | M05 | `lse_inserir_ordenado` | lista ou comparador `NULL`; reinserção | devolve 0 sem alterar; lista consistente | | |
| T33 | M06 | `pilha_*` | ordem LIFO, topo sem remover, pilhas independentes | ordem correta | | |
| T34 | M06 | `pilha_destruir` | com e sem callback | callback uma vez por carga | | |
| T35 | M06 | `pilha` (teste próprio) | empilhar, desempilhar e empilhar intercalados | ordem de saída D, B, A | | |
| T36 | M07 | `player_*` | navegação, limites, ramificação | atual correta após cada passo | | |
| T37 | M07 | `player` (teste próprio) | repetir música; sequência longa; novo toque descarta o avanço | estado conforme contrato | | |
| T38 | M08 | `fila_*` | ordem FIFO, frente sem remover, destruição com callback | ordem correta | | |
| T39 | M08 | `lse` (operações mistas) | inserir, remover e ordenar misturados | `fim` e `tamanho` consistentes | | |


## Casos-limite

### Estrutura vazia:

- M02: validamos a inicialização de uma lista vazia, apresentando `inicio == NULL` e `tamanho == 0`.
- M02: confirmamos que `lse_primeiro` devolve `NULL` quando não há elementos armazenados.
- M02: testamos a liberação de uma lista vazia sem o uso de callback.
- M03: os cenários previstos no arquivo de teste original mantêm os marcadores `assert(1==0)`, seguindo a instrução do professor.

### Falha de alocação (estratégia de simulação):

Não foi simulada falha de alocação nos testes executados até o momento.

A estratégia definida para validar esses cenários consiste em utilizar um `malloc` substituto (wrapper) durante os testes, configurado para falhar determinísticamente na $N$-ésima chamada. Dessa forma, será possível verificar se funções como `lse_criar`, `lse_inserir_inicio`, `lse_inserir_ordenado`, `pilha_criar`, `player_criar` e `fila_criar` devolvem `NULL` ou `0` de forma limpa, liberando quaisquer recursos parcialmente alocados e mantendo a integridade das estruturas já existentes.

## Memória

### Comandos de compilação e execução

Todos os comandos foram rodados a partir do diretório raiz `TRABALHO_MINIPLAYER`.

**Testes individuais:**

```bash
make test_m01
make test_m02
make test_m03
```

Resultados:

- M01: rodada finalizada com sucesso.
- M02: rodada finalizada com sucesso.
- M03: compilação bem-sucedida, porém execução interrompida pelo `assert(1==0)` proposital.

**Teste integrado e suíte principal:**

```bash
make test
make test_missoes
make all
```

**Verificação adicional da lista:**

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -g \
-Iinclude tests/test_lse.c src/lse.c -o /tmp/test_lse_root

/tmp/test_lse_root
```

Adicionalmente, foi rodado um teste auxiliar temporário voltado à M03, empregando AddressSanitizer e UndefinedBehaviorSanitizer para validar inserção, cargas genéricas e callback destrutor. Nenhuma falha foi detectada durante essa análise.

### Ferramentas utilizadas

- **GCC:** compilação do código-fonte em C.
- **GNU Make:** automação e execução dos testes isolados e integrados.
- **WSL (Windows Subsystem for Linux):** ambiente de execução e linha de comando.
- **AddressSanitizer e UndefinedBehaviorSanitizer:** detecção de vazamentos, acessos inválidos e comportamentos indefinidos.

### Problemas encontrados e corrigidos

1. **Ausência de cabeçalhos:** o kit inicial não trazia alguns arquivos `.h` indispensáveis. Os cabeçalhos faltantes foram adicionados para viabilizar a compilação dos módulos.
2. **Criação e inicialização da LSE:** foi preciso assegurar que uma lista recém-inicializada apresentasse ponteiros nulos e tamanho zerado.
3. **Gerenciamento de memória:** foram estruturadas desalocações distintas para os nós e para as cargas, recorrendo ao callback destrutor quando aplicável.
4. **Generalidade da lista:** foram adotadas cargas do tipo `void *` e funções de callback para comparação, eliminando o acoplamento direto entre o módulo `lse` e o tipo `t_musica`.
5. **Testes da M03:** as asserções `assert(1==0)` foram mantidas intactas segundo a recomendação do professor. A interrupção na M03 foi documentada como esperada, evitando confundi-la com reprovação da lógica.
6. **Integração dos Makefiles:** foi incorporado o suporte à detecção automática das missões, viabilizando o disparo dos testes diretamente pelo Makefile raiz.

## Conclusão

As funcionalidades iniciais das missões M01 a M03 foram validadas, e a estrutura do relatório está preparada para receber os resultados da execução das suítes de M05 a M08 (T30 a T39) assim que forem rodadas no ambiente.