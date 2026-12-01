
#include "menu.h"
#include <allegro5/allegro_primitives.h>

void desenharMenu(ALLEGRO_BITMAP* imagemMenu) {
    al_draw_scaled_bitmap(
        imagemMenu,
        0, 0,
        al_get_bitmap_width(imagemMenu),
        al_get_bitmap_height(imagemMenu),
        0, 0,
        1920, 1080,
        0
    );
}

int clicarMenu(int mouseX, int mouseY) {

    // Botao JOGAR
    if (mouseX >= 650 && mouseX <= 1270 &&
        mouseY >= 660 && mouseY < 800)
        return 1;

    // Botao SOBRE
    if (mouseX >= 650 && mouseX <= 1270 &&
        mouseY >= 800 && mouseY < 915)
        return 2;

    // Botao SAIR
    if (mouseX >= 650 && mouseX <= 1270 &&
        mouseY >= 915 && mouseY <= 1030)
        return 3;

    return 0;
}
