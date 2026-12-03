/* Testes aditivos da M03. Executar a partir da raiz com o Makefile incremental. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"

typedef struct { int id; char titulo[16]; } registro_t;

static const void *esperados[4];
static int visitas;
static void verificar_ordem(void *carga) {
    assert(visitas < 4);
    assert(carga == esperados[visitas]);
    visitas++;
}

static int destruidas;
static void destruir_int(void *carga) {
    destruidas++;
    free(carga);
}
static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);
    visitas = 0;
    lse_percorrer(l, verificar_ordem);
    assert(visitas == 0);
    lse_destruir(l, NULL);
}
static void teste_encadeamento_e_percurso(void) {
    int a = 1, b = 2, c = 3;
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_inserir_inicio(l, &a) == 1);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &a);
    visitas = 0; esperados[0] = &a;
    lse_percorrer(l, verificar_ordem);
    assert(visitas == 1);
    assert(lse_inserir_inicio(l, &b) == 1);
    assert(lse_inserir_inicio(l, &c) == 1);
    assert(lse_tamanho(l) == 3);
    visitas = 0; esperados[0] = &c; esperados[1] = &b; esperados[2] = &a;
    lse_percorrer(l, verificar_ordem);
    assert(visitas == 3);
    lse_destruir(l, NULL);
}
static void teste_carga_generica(void) {
    int n = 7;
    registro_t r = {1, "A"};
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_inserir_inicio(l, &n) == 1);
    assert(lse_inserir_inicio(l, &r) == 1);
    assert(lse_primeiro(l) == &r);
    visitas = 0; esperados[0] = &r; esperados[1] = &n;
    lse_percorrer(l, verificar_ordem);
    assert(visitas == 2);
    lse_destruir(l, NULL);
}
static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    destruidas = 0;
    for (int i = 0; i < 3; i++) {
        int *p = malloc(sizeof *p);
        assert(p != NULL);
        *p = i;
        assert(lse_inserir_inicio(l, p) == 1);
    }
    lse_destruir(l, destruir_int);
    assert(destruidas == 3);
}
int main(void) {
    teste_lista_vazia();
    teste_encadeamento_e_percurso();
    teste_carga_generica();
    teste_destruicao_com_callback();
    assert(lse_inserir_inicio(NULL, NULL) == 0);
    puts("M03: todos os testes passaram.");
    return 0;
}