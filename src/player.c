#include "player.h"
#include "pilha.h"
#include <stddef.h>
#include <stdlib.h>

struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof(t_player));
    if(p == NULL){
        return NULL;
    }
    p->atual = NULL;
    p->historico = pilha_criar();
    p->avanco = pilha_criar();
    if(p->historico == NULL || p->avanco == NULL){
        pilha_destruir(p->historico, NULL);
        pilha_destruir(p->avanco, NULL);
        free(p);
        return NULL;
    }
    return p;
}

t_musica *player_atual(const t_player *p) {
    if(p == NULL){
        return NULL;
    }
    return p->atual;
}

void player_destruir(t_player *p) {
    if(p == NULL){
        return;
    }
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    free(p);
}

int player_reproduzir(t_player *p, t_musica *m) {
    if(p == NULL || m == NULL){
        return 0;
    }
    if(p->atual == m){
        return 1;
    }
    if(p->atual != NULL){
        if(pilha_empilhar(p->historico, p->atual) == 0){
            return 0;
        }
    }
    p->atual = m;
    while(pilha_desempilhar(p->avanco) != NULL){
    }
    return 1;
}

int player_anterior(t_player *p) {
    if(p == NULL){
        return 0;
    }
    t_musica *anterior = pilha_topo(p->historico);
    if(anterior == NULL){
        return 0;
    }
    if(pilha_empilhar(p->avanco, p->atual) == 0){
        return 0;
    }
    pilha_desempilhar(p->historico);
    p->atual = anterior;
    return 1;
}

int player_avancar(t_player *p) {
    if(p == NULL){
        return 0;
    }
    t_musica *proxima = pilha_topo(p->avanco);
    if(proxima == NULL){
        return 0;
    }
    if(pilha_empilhar(p->historico, p->atual) == 0){
        return 0;
    }
    pilha_desempilhar(p->avanco);
    p->atual = proxima;
    return 1;
}
