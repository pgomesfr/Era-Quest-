#ifndef OBJETIVOS_H
#define OBJETIVOS_H

#include <stdbool.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>

void desenharObjetivos(ALLEGRO_FONT* fonteTitulo,
    ALLEGRO_FONT* fonteTexto);

bool clicarObjetivos(int mouseX, int mouseY);

#endif