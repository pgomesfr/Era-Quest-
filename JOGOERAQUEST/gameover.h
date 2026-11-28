#ifndef GAMEOVER_H
#define GAMEOVER_H

#include <stdbool.h>
#include <allegro5/allegro.h>

typedef struct {
    ALLEGRO_BITMAP* fundo;
    int largura;
    int altura;
    float btn_x1;
    float btn_y1;
    float btn_x2;
    float btn_y2;
    bool mouse_sobre;
} TelaGameOver;

bool gameover_init(TelaGameOver* t, const char* caminho, int largura, int altura);
bool gameover_evento(TelaGameOver* t, ALLEGRO_EVENT* ev);
void gameover_desenhar(TelaGameOver* t);
void gameover_destroy(TelaGameOver* t);

#endif