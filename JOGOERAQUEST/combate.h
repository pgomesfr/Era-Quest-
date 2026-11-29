#pragma once
#include <stdbool.h>
#include <allegro5/allegro.h>

/* fase: 1 = T-Rex, 2 = Anubis.
   cenarioFase e nox sao usados para montar a tela da fase 2
   (a fase 1 continua usando o boss.jpg). */
void iniciarCombate(int fase, ALLEGRO_BITMAP* cenarioFase, ALLEGRO_BITMAP* nox);
void atualizarCombate(ALLEGRO_EVENT* evento);
void desenharCombate(void);
bool combateTerminou(void);
bool jogadorVenceu(void);
bool perdeuCombate(void);
bool solicitouProximaFase(void);
void finalizarCombate(void);
