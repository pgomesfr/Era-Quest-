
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

    // Botão JOGAR
    if (mouseX >= 640 && mouseX <= 1280 &&
        mouseY >= 680 && mouseY <= 830)
        return 1;

    // Botão SAIR
    if (mouseX >= 640 && mouseX <= 1280 &&
        mouseY >= 835 && mouseY <= 990)
        return 3;

    return 0;
}
