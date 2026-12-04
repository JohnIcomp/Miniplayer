# Diário de bordo
## Missão M01 — 11/11
- Integrantes e papéis: John Kennedy de Almeida Castro (Codificação e Teste) e João Pedro do Nascimento Seixas (Documentação)
- Objetivo: preparar o ambiente de compilação (GCC e Make) e implementar o módulo música (musica_criar e musica_destruir) com alocação dinâmica de memória.
- O que implementamos: Foi implementado `musica_criar` e `musica_destruir`. A Implementação armazena o ID, título, artista e duração da música, realizando cópias independentes das strings.
- Decisão técnica e justificativa: Utilizamos alocação dinâmica para armazenar os dados da música. As strings são copiadas para evitar que alterações nas variáveis originais modifiquem os dados armazenados, garantindo também a liberação dos recursos alocados.
- Problema encontrado e solução: Ao rodar make build/test_musica no PowerShell, foi criada uma pasta chamada "-p" e o executável não foi gerado. Causa: o Makefile usa comandos de Linux (mkdir -p), que o PowerShell do Windows não entende. Solução: apagar a pasta "-p" e passar a usar um terminal compatível com Linux (WSL com Ubuntu ou Git Bash).
- Evidências de testes: Testamos a criação de uma música, a integridade dos seus atributos, a independência das strings, a destruição de uma música e a passagem de ponteiro `NULL` em `build/test_musica`. Os testes passaram.
- Próxima ação: Iniciar a implementação da lista simplesmente encadeada na M02.

## Missão M02 — 13/11
- Integrantes e papéis: João Pedro do Nascimento Seixas (Codicação) e John Kennedy de Almeida Castro (Documentação)
- Objetivo: Implementar a criação de uma lista simplesmente encadeada vazia, suas consultas básicas e a preparação de sua estrutura.
- O que implementamos: Estruturamos `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir`, permitindo inicializar uma lista vazia e consultar seu tamanho e primeiro elemento.
- Decisão técnica e justificativa: Representamos uma lista vazia com `inicio = NULL` e `tamanho = 0`. Mantivemos a estrutura dos nós como um detalhe interno de `lse.c`, evitando expor sua implementação para outros módulos.
- Problema encontrado e solução: As funções estavam inicialmente como stubs e não atendiam aos contratos esperados pelos testes. Implementamos os comportamentos necessários e completamos a interface da lista para permitir sua utilização pelos demais módulos.
- Evidências de testes: Verificamos se a lista era criada corretamente, se seu tamanho inicial era zero e se o primeiro elemento retornava `NULL`.
- Próxima ação: Implementar a base completa da lista simplesmente encadeada genérica e a inserção de elementos no início na M03.

## Missão M03 — 16/11
- Integrantes e papéis: John Kennedy de Almeida Castro (codificação) e João Pedro do Nascimento Seixas (Documentação)
- Objetivo: implementar a base da lista simplesmente encadeada genérica (criar, tamanho, primeiro, inserir no início e destruir), mantendo t_elem escondido em lse.c e t_lse como tipo opaco.
- O que implementamos: lse_criar, lse_tamanho, lse_primeiro, lse_inserir_inicio, além da função auxiliar interna criar_elem_lse.
- Decisão técnica e justificativa: Mantivemos `t_elem` privado em `lse.c` e utilizamos carga genérica (`void *`) para permitir operações sobre diferentes tipos de dados sem tornar a lista dependente da estrutura de músicas, centralizando a criação dos nós em `criar_elem_lse`.
- Problema encontrado e solução: Foi necessário garantir que a inserção atualizasse corretamente o ponteiro inicial e o tamanho da lista sem perder o encadeamento dos nós existentes.
- Evidências de testes: Verificamos a criação da lista vazia, consultas iniciais e inserções no início da lista, confirmando a atualização correta do topo e do contador de elementos.
- Próxima ação: Implementar a inserção no fim, a remoção do início, a busca por chave, a remoção específica e a destruição completa da lista na M04.

## Missão M04 — 18/11
- Integrantes e papéis: João Pedro do Nascimento Seixas (Codificação) e John Kennedy de Almeida Castro (Documentação e teste)
- Objetivo: implementar inserção no fim, remoção do início, busca e remoção por chave, usando um comparador recebido por callback.
- O que implementamos: lse_inserir_fim, lse_remover_inicio, lse_buscar e lse_remover, lse_destruir.
- Decisão técnica e justificativa: Optamos por não adicionar um ponteiro para o último nó, realizando o percurso da lista durante a inserção no fim. Utilizamos callbacks de comparação para manter a estrutura genérica e independente do tipo `t_musica`. A remoção libera somente o nó, devolvendo a carga para que sua liberação seja responsabilidade de quem utiliza a lista, enquanto `lse_destruir` utiliza callback destrutor opcional.
- Problema encontrado e solução: Foi necessário tratar diferentes situações de remoção, como listas vazias, remoção do único elemento, remoção no meio e no final da lista, além de chaves duplicadas. Corrigimos as atualizações dos ponteiros e do tamanho para preservar os invariantes.
- Evidências de testes: Verificamos inserção no fim, busca de elementos em diferentes posições, remoções no início, meio e fim, chaves duplicadas, cargas genéricas, argumentos inválidos e liberação via `lse_destruir`.
- Próxima ação: testar busca e remoção (início, meio, fim, chave inexistente) e seguir para a M05 (inserção ordenada).

## Missão M05 — 23/11
- Integrantes e papéis: João Pedro do Nascimento Seixas (Codificação) e John Kennedy de Almeida Castro (Documentação e teste)
- Objetivo: fazer a biblioteca receber músicas na posição certa, sem ordenar a coleção inteira depois de cada inserção. Então, vamos implementar o `lse_inserir_ordenado` para resolver isso.
- O que implementamos: lse_inserir_ordenado.
- Decisão técnica e justificativa: Optamos por inserir cada elemento já na posição correta, em vez de ordenar a lista depois, o que custa O(n) no pior caso, pois a lista pode ser percorrida até o fim. Utilizamos o callback de comparação para que o critério de ordem (título, duração ou identificador) seja definido por quem usa a lista, mantendo `lse.c` independente do tipo `t_musica`. A inserção aloca apenas o novo nó, sem copiar a carga, e retorna 0, sem alterar a lista, quando os argumentos são inválidos ou a alocação falha.
- Problema encontrado e solução: A primeira versão da função não verificava lista ou comparador `NULL`, o que causava falha de execução com argumentos inválidos; acrescentamos a verificação no início, antes de criar o nó, para não deixar memória perdida. Também ajustamos a chamada do comparador para `comparar(carga_existente, carga_nova)`, conforme o enunciado. Ao executar os testes, rodamos o `make` de dentro da pasta `src`, que não encontra `missoes/M05`; passamos a rodá-lo na raiz do projeto. No PowerShell, o `mkdir -p` do Makefile criou uma pasta "-p" e interrompeu a compilação; passamos a usar o Git Bash.
- Evidências de testes: Executamos `make CC=gcc -f missoes/M05/Makefile.incremental test_m05` no WSL e verificamos inserção ordenada em lista vazia, no início, no meio e no fim, empates estáveis com registros de música, argumentos inválidos (lista e comparador `NULL`) e reinserção após remoção. A saída foi "M05: todos os testes passaram.".
- Próxima ação: Implementar o TAD Pilha por composição com a lista na M06.

## Missão M06 — 25/11
- Integrantes e papéis: John Kennedy de Almeida Castro (Codificação) e João Pedro do Nascimento Seixas (Documentação e teste)
- Objetivo: Implementar o TAD Pilha (LIFO) por composição, reutilizando a lista simplesmente encadeada, sem duplicar o encadeamento.
- O que implementamos: Implementamos pilha_criar, pilha_empilhar,pilha_desempilhar, pilha_topo e pilha_destruir em src/pilha.c. Cada operação delega para uma função da lista: lse_criar, lse_inserir_inicio, lse_remover_inicio, lse_primeiro e lse_destruir.
- Decisão técnica e justificativa: Optamos por guardar uma lista dentro da pilha (`struct pilha { t_lse *lista; }`) e usar o início da lista como topo, o que mantém empilhar, desempilhar e consultar o topo em O(1); a destruição é O(n). A pilha não copia cargas: pilha_desempilhar devolve a carga sem liberá-la, e pilha_destruir repassa o callback opcional, que pode ser NULL quando as cargas pertencem a outra estrutura (como as músicas da biblioteca). Em pilha_criar, a pilha é liberada se a criação da lista falhar, evitando vazamento. Cada função verifica se a pilha é NULL antes de delegar, pois lse_remover_inicio usa assert. Usamos cargas diferentes de NULL, porque NULL também indica pilha vazia.
- Problema encontrado e solução: O Makefile.incremental da M06 usa `$(CC)`, que não existia no nosso ambiente (`cc` não encontrado); resolvemos passando CC=gcc na chamada do make. No PowerShell, o mkdir -p do Makefile criou uma pasta "-p" e interrompeu a compilação; passamos a usar o Git Bash, onde o comando funciona.
- Evidências de testes: Executamos `make CC=gcc -f missoes/M06/Makefile.incremental test_m06`. A compilação ocorreu com `-Wall -Wextra -Wpedantic`, sem avisos, e a saída foi "M06: todos os testes passaram.". O teste cobre ordem LIFO, topo sem remoção, pilhas independentes, destruição com callback e argumentos NULL.
- Próxima ação: Integrar a pilha ao histórico de reprodução na M07.

## Missão M07 — 27/11
- Integrantes e papéis: João Pedro do Nascimento Seixas (Codificação) e John Kennedy de Almeida Castro (Documentação e teste)
- Objetivo: Implementar o controlador de reprodução (player), com navegação entre músicas (anterior e avançar), usando duas instâncias independentes da pilha da M06.
- O que implementamos: Criamos include/player.h e src/player.c com `player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual` e `player_destruir`. A representação é privada: uma referência para a música atual e duas pilhas, o histórico e o avanço.
- Decisão técnica e justificativa: Optamos por guardar apenas referências para as músicas, sem copiá-las, e por destruir as pilhas com callback NULL, para que o player nunca libere músicas que pertencem à biblioteca. Em `player_reproduzir`, a música atual vai para o histórico e o avanço é esvaziado, o que custa O(k), sendo k o tamanho do avanço; escolher a mesma música é sucesso sem alteração. Em `player_anterior` e `player_avancar`, consultamos o topo, empilhamos no destino e só então removemos da origem, de modo que uma falha de alocação preserva o estado anterior; essas duas operações são O(1). Nunca empilhamos NULL, e o player usa apenas a interface pública de pilha.h, sem acessar nós ou listas internas.
- Problema encontrado e solução: Ao executar o teste, o Windows bloqueou a execução do programa compilado (erro 4551, política de controle de aplicativos), embora a compilação tivesse funcionado. Instalamos o WSL (Ubuntu) e passamos a compilar e executar os testes nele, onde os programas rodam como binários Linux e não sofrem o bloqueio.
- Evidências de testes: `Saída do Teste:` "M07: todos os testes passaram."
- Próxima ação: Implementar a fila (FIFO) por composição com a lista na M08.

## Missão M08 — 30/11
- Integrantes e papéis: John Kennedy de Almeida Castro (Codificação) e João Pedro do Nascimento Seixas (Documentação e teste)
- Objetivo: Implementar o TAD Fila (FIFO) por composição com a lista simplesmente encadeada e otimizar a inserção no final da lista com um ponteiro para o último nó, sem alterar a interface pública.
- O que implementamos: Implementamos `fila_criar`, `fila_enfileirar`, `fila_desenfileirar`, `fila_frente` e `fila_destruir` em src/fila.c, delegando para `lse_criar`, `lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`. Em src/lse.c, acrescentamos o campo privado fim à `struct lse` e passamos a atualizá-lo em `lse_criar`, `lse_inserir_inicio`, `lse_inserir_fim`, `lse_remover_inicio`, `lse_remover` e `lse_inserir_ordenado`.
- Decisão técnica e justificativa: Guardamos o ponteiro fim apenas na representação privada da lista, de modo que lse.h e os contratos anteriores não mudaram. Com ele, `lse_inserir_fim` liga o novo nó diretamente ao último, sem percorrer a lista: `fila_enfileirar` passou de O(n) para O(1), o que verificamos por inspeção do código, já que não há mais laço na função. `fila_desenfileirar` e `fila_frente` continuam O(1); `lse_remover` e `lse_inserir_ordenado` continuam O(n). Os invariantes são: lista vazia com inicio e fim nulos, lista com um nó com inicio == fim, e fim->prox == NULL. Ao retirar o único nó, fim passa a NULL; ao remover o último nó por chave, fim passa a ser o nó anterior; na inserção ordenada, se o novo nó fica sem sucessor, ele vira o fim. A fila não copia cargas: `fila_desenfileirar` devolve a carga sem liberá-la e `fila_destruir` repassa o callback opcional.
- Problema encontrado e solução: O Makefile.incremental da M08 usa `$(CC)`, que não existia no nosso ambiente; passamos CC=gcc na chamada do make.
- Evidências de testes: Antes da otimização, executamos `make CC=gcc -f missoes/M08/Makefile.incremental test_m08` e `make CC=gcc build/test_fila && ./build/test_fila`, com as saídas "M08: testes aprovados" e "test_fila: OK".
- Próxima ação: Integrar a fila ao controlador player na M09.

## Missão M09 — 02/12
- Integrantes e papéis: João Pedro do Nascimento Seixas (Codificação) e John Kennedy de Almeida Castro (Documentação e teste)
- Objetivo: Integrar a fila de próximas músicas ao controlador `player`, que já tinha o histórico e o avanço, de modo que o player passe a combinar fila, música atual e navegação.
- O que implementamos: Acrescentamos ao `player` o campo privado `fila` e as funções `player_enfileirar`, `player_proxima` e `player_proximo`. Tambem passams a criar a fila em `player_criar` e a destruí-la em `player_destruir`.
- Decisão técnica e justificativa: Reutilizamos `player_reproduzir` dentro de `player_proximo`: a música da frente da fila vira a atual, a anterior vai para o histórico e o avanço é esvaziado, e só depois ela é retirada da fila; assim, se a reprodução falhar, a fila continua intacta. `player_proxima` apenas consulta a frente, sem retirá-la, e a navegação (anterior e avançar) não altera a fila. A fila, como as pilhas, guarda apenas referências e é destruída com callback NULL, pois as músicas pertencem à biblioteca. `player_enfileirar` rejeita player ou música NULL. Enfileirar e consultar a próxima são O(1); `player_proximo` custa O(k), sendo k o tamanho do avanço, por causa de `player_reproduzir`.
- Problema encontrado e solução: No primeiro teste, `player_criar` não criava a fila (o campo `fila` ficava sem inicializar) e `player_destruir` não a destruía, o que fazia o teste falhar e causaria vazamento; passamos a criar a fila junto das pilhas, liberando tudo em caso de falha, e a destruí-la em `player_destruir`. Também foi preciso incluir src/fila.c no Makefile do teste da M07, que passou a depender da fila por causa do player, e passar o compilador (CC=gcc) ao make.
- Evidências de testes: Executamos `make test_m09` e a saída foi "M09: testes aprovados.". O teste cobre fila e atual, consulta da próxima sem retirar, avançar para a próxima, voltar com `player_anterior`, argumentos NULL, instâncias independentes e músicas intactas depois de `player_destruir`.
- Próxima ação: 

## Missão M10 — 04/12
- Integrantes e papéis: John Kennedy de Almeida Castro (Codificação) e João Pedro do Nascimento Seixas (Documentação e teste)
- Objetivo: 
- O que implementamos:
- Decisão técnica e justificativa: 
- Problema encontrado e solução: 
- Evidências de testes: Realizar os testes finais (M11) e preparar a apresentação (M12).

> Duplicar esta seção a cada missão e alternar os papéis na dupla.