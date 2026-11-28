#include "gameover.h"
#include <allegro5/allegro_primitives.h>

bool gameover_init(TelaGameOver* t, const char* caminho, int largura, int altura)
{
    t->fundo = al_load_bitmap(caminho);
    if (!t->fundo) {
        return false;
    }

    t->largura = largura;
    t->altura = altura;
    t->btn_x1 = largura * 0.284f;
    t->btn_x2 = largura * 0.717f;
    t->btn_y1 = altura * 0.648f;
    t->btn_y2 = altura * 0.795f;
    t->mouse_sobre = false;

    return true;
}

static bool mouse_no_botao(TelaGameOver* t, int x, int y)
{
    return x >= t->btn_x1 && x <= t->btn_x2 && y >= t->btn_y1 && y <= t->btn_y2;
}

bool gameover_evento(TelaGameOver* t, ALLEGRO_EVENT* ev)
{
    if (ev->type == ALLEGRO_EVENT_MOUSE_AXES) {
        t->mouse_sobre = mouse_no_botao(t, ev->mouse.x, ev->mouse.y);
    }

    if (ev->type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && ev->mouse.button == 1) {
        if (mouse_no_botao(t, ev->mouse.x, ev->mouse.y)) {
            return true;
        }
    }

    if (ev->type == ALLEGRO_EVENT_KEY_DOWN && ev->keyboard.keycode == ALLEGRO_KEY_ENTER) {
        return true;
    }

    return false;
}

void gameover_desenhar(TelaGameOver* t)
{
    al_draw_scaled_bitmap(t->fundo,
        0, 0,
        al_get_bitmap_width(t->fundo),
        al_get_bitmap_height(t->fundo),
        0, 0,
        t->largura, t->altura,
        0);
}

void gameover_destroy(TelaGameOver* t)
{
    if (t->fundo) {
        al_destroy_bitmap(t->fundo);
        t->fundo = NULL;
    }
}