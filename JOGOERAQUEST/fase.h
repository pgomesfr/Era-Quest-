#pragma once
#include <stdbool.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "jogador.h"

/* Logica comum das fases 2 e 3. Os dados de cada uma ficam em fase2.c e fase3.c */

#define MAX_RELIQUIAS 3

typedef struct {
    const char* arquivo;
    float centroX;       /* posicao horizontal */
    float baseY;         /* topo da plataforma onde ela fica */
    const char* subtitulo1;
    const char* texto1;
    const char* subtitulo2;
    const char* texto2;
} DadosReliquia;

typedef struct {
    const char* cenario;
    float inicioX, inicioY;
    const Plataforma* plataformas;
    int totalPlataformas;
    const Plataforma* perigos;   /* espinhos e lava: encostou, morreu */
    int totalPerigos;
    Plataforma portal;
    const DadosReliquia* reliquias;
    int totalReliquias;          /* no maximo MAX_RELIQUIAS */
} DadosFase;

extern const DadosFase dadosFase2;
extern const DadosFase dadosFase3;

typedef enum {
    FASE_CONTINUA,
    FASE_MORREU,
    FASE_BOSS
} ResultadoFase;

/* Carrega as imagens e zera o estado da fase. Retorna false se faltar arquivo. */
bool faseIniciar(const DadosFase* dados, Jogador* j);
/* Chamar a cada tick do timer. */
ResultadoFase faseAtualizar(Jogador* j, bool esquerda, bool direita, bool pular);
void faseClique(int mouseX, int mouseY);
void faseDesenhar(const Jogador* j, ALLEGRO_BITMAP* nox,
    ALLEGRO_FONT* fonte, ALLEGRO_FONT* fonteTitulo);
ALLEGRO_BITMAP* faseCenario(void);
void faseFinalizar(void);
