#include "musica.h"
#include "string.h"
#include "stdlib.h"
#include <stddef.h>
#include <assert.h>
/* M01: substituir stubs por alocacao, copia segura de strings e free. */

t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao) {
    if(titulo == NULL || artista == NULL){
        return NULL;
    }
    t_musica* nova = malloc(sizeof(t_musica));
    if(nova == NULL){
        return NULL;
    }
    nova->id = id;
    strncpy(nova->titulo, titulo, sizeof(nova->titulo) - 1);
    nova->titulo[sizeof(nova->titulo) - 1] = '\0';
    strncpy(nova->artista, artista, sizeof(nova->artista) - 1);
    nova->artista[sizeof(nova->artista) - 1] = '\0';
    nova->duracao = duracao;
    return nova;
}

void musica_destruir(void *carga) {
    free(carga);
}
