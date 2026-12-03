#include "objetivos.h"
#include <allegro5/allegro_primitives.h>

void desenharObjetivos(ALLEGRO_FONT* fonteTitulo,
    ALLEGRO_FONT* fonteTexto) {

    // Escurecer o cenario
    al_draw_filled_rectangle(
        0, 0, 1920, 1080,
        al_map_rgba(0, 0, 0, 180)
    );

    // Painel principal
    al_draw_filled_rounded_rectangle(
        360, 190, 1560, 890, 20, 20,
        al_map_rgb(20, 35, 30)
    );

    // Borda do painel
    al_draw_rounded_rectangle(
        360, 190, 1560, 890, 20, 20,
        al_map_rgb(180, 160, 90), 4
    );

    // Titulo
    al_draw_text(
        fonteTitulo,
        al_map_rgb(255, 215, 100),
        960, 250,
        ALLEGRO_ALIGN_CENTER,
        "OBJETIVOS DA MISSAO"
    );

    // Texto dos objetivos
    al_draw_multiline_text(
        fonteTexto,
        al_map_rgb(255, 255, 255),
        960, 370,
        1050, 50,
        ALLEGRO_ALIGN_CENTER,
        "Explore o cenario e colete as reliquias para obter informacoes.\n\n"
        "Utilize os conhecimentos adquiridos para responder\n"
        "as perguntas durante o combate.\n\n"
        "Atravesse o portal, derrote o inimigo e avance para a proxima era."
    );

    // Botao iniciar
    al_draw_filled_rounded_rectangle(
        710, 740, 1210, 840, 12, 12,
        al_map_rgb(40, 110, 65)
    );

    al_draw_rounded_rectangle(
        710, 740, 1210, 840, 12, 12,
        al_map_rgb(180, 160, 90), 3
    );

    al_draw_text(
        fonteTitulo,
        al_map_rgb(255, 255, 255),
        960, 765,
        ALLEGRO_ALIGN_CENTER,
        "INICIAR MISSAO"
    );
}

bool clicarObjetivos(int mouseX, int mouseY) {
    return mouseX >= 710 && mouseX <= 1210 &&
        mouseY >= 740 && mouseY <= 840;
}