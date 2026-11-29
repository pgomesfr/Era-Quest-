#pragma once
#include <stdbool.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include "jogador.h"

typedef enum {
    FASE2_CONTINUA,
    FASE2_MORREU,
    FASE2_BOSS
} ResultadoFase2;

/* Carrega as imagens e zera o estado da fase. Retorna false se faltar arquivo. */
bool fase2Iniciar(Jogador* j);
/* Chamar a cada tick do timer. */
ResultadoFase2 fase2Atualizar(Jogador* j, bool esquerda, bool direita, bool pular);
void fase2Clique(int mouseX, int mouseY);
void fase2Desenhar(const Jogador* j, ALLEGRO_BITMAP* nox,
    ALLEGRO_FONT* fonte, ALLEGRO_FONT* fonteTitulo);
ALLEGRO_BITMAP* fase2Cenario(void);
void fase2Finalizar(void);
