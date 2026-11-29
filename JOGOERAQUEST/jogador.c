#include "jogador.h"

#define GRAVIDADE 0.7f
#define VELOCIDADE 6.0f
#define FORCA_PULO -24.0f
#define VELOCIDADE_ANIMACAO 5
#define FRAME_LARGURA 256
#define FRAME_ALTURA 360
#define LARGURA_DESENHO 152
#define ALTURA_DESENHO 135

bool colide(float x, float y, float w, float h, Plataforma p) {
    return x + w > p.x && x < p.x + p.w &&
        y + h > p.y && y < p.y + p.h;
}

void jogadorResetar(Jogador* j, float x, float y) {
    j->x = x;
    j->y = y;
    j->velocidadey = 0;
    j->frameAtual = 0;
    j->linhaAtual = 0;
    j->contadorAnimacao = 0;
    j->pisandonochao = false;
    j->olharparaesquerda = false;
}

void jogadorAtualizar(Jogador* j, bool esquerda, bool direita, bool pular,
    const Plataforma* plataformas, int total) {

    float velocidadex = 0;

    if (esquerda) {
        velocidadex = -VELOCIDADE;
        j->olharparaesquerda = true;
    }

    if (direita) {
        velocidadex = VELOCIDADE;
        j->olharparaesquerda = false;
    }

    if (j->pisandonochao && pular) {
        j->velocidadey = FORCA_PULO;
    }

    j->velocidadey += GRAVIDADE;

    j->x += velocidadex;
    for (int i = 0; i < total; i++) {
        Plataforma p = plataformas[i];
        if (colide(j->x, j->y, LARGURA_NOX, ALTURA_NOX, p)) {
            if (velocidadex > 0) {
                j->x = p.x - LARGURA_NOX;
            }
            else if (velocidadex < 0) {
                j->x = p.x + p.w;
            }
        }
    }

    j->y += j->velocidadey;
    j->pisandonochao = false;
    for (int i = 0; i < total; i++) {
        Plataforma p = plataformas[i];
        if (colide(j->x, j->y, LARGURA_NOX, ALTURA_NOX, p)) {
            if (j->velocidadey > 0) {
                j->y = p.y - ALTURA_NOX;
                j->pisandonochao = true;
            }
            else if (j->velocidadey < 0) {
                j->y = p.y + p.h;
            }
            j->velocidadey = 0;
        }
    }

    int novoEstado;

    if (!j->pisandonochao) {
        novoEstado = (j->velocidadey < 0) ? 1 : 2;
    }
    else {
        novoEstado = 0;
    }

    if (novoEstado != j->linhaAtual) {
        j->linhaAtual = novoEstado;
        j->frameAtual = 0;
        j->contadorAnimacao = 0;
    }

    if (j->linhaAtual == 0) {

        if (velocidadex != 0) {
            j->contadorAnimacao++;

            if (j->contadorAnimacao >= VELOCIDADE_ANIMACAO) {
                j->frameAtual++;

                if (j->frameAtual >= 4) {
                    j->frameAtual = 0;
                }

                j->contadorAnimacao = 0;
            }
        }
        else {
            j->frameAtual = 0;
            j->contadorAnimacao = 0;
        }
    }
    else if (j->frameAtual < 3) {
        j->contadorAnimacao++;

        if (j->contadorAnimacao >= VELOCIDADE_ANIMACAO) {
            j->frameAtual++;
            j->contadorAnimacao = 0;
        }
    }
}

void jogadorDesenhar(const Jogador* j, ALLEGRO_BITMAP* nox) {
    if (!nox)
        return;

    al_draw_scaled_bitmap(
        nox,
        j->frameAtual * FRAME_LARGURA,
        j->linhaAtual * FRAME_ALTURA,
        FRAME_LARGURA,
        FRAME_ALTURA,
        j->x - (LARGURA_DESENHO - LARGURA_NOX) / 2,
        j->y - (ALTURA_DESENHO - ALTURA_NOX),
        LARGURA_DESENHO,
        ALTURA_DESENHO,
        j->olharparaesquerda ? ALLEGRO_FLIP_HORIZONTAL : 0
    );
}
