#include <stdio.h>
#include <stdbool.h>
#include "combate.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

static ALLEGRO_BITMAP* fundoCombate = NULL;
static ALLEGRO_FONT* fontePergunta = NULL;
static ALLEGRO_FONT* fonteResposta = NULL;

static int vidaNox = 100;
static int vidaTrex = 100;

static int perguntaAtual = 0;

static bool terminou = false;
static bool venceu = false;
static bool proximaFaseSolicitada = false;

static int faseAtual = 1;
static ALLEGRO_BITMAP* anubis = NULL;
static ALLEGRO_BITMAP* cenarioBoss = NULL; /* pertence a fase, nao destruir aqui */
static ALLEGRO_BITMAP* spriteNox = NULL;   /* pertence ao main, nao destruir aqui */

/* Animacoes do anubis.png: cada linha e uma animacao */
#define ANUBIS_FRAME_L 210
#define ANUBIS_FRAME_A 150
enum { ANUBIS_PARADO, ANUBIS_ATAQUE, ANUBIS_DANO, ANUBIS_MORTE };
static const int anubisFrames[] = { 9, 9, 3, 6 };
static int animacaoAnubis = ANUBIS_PARADO;
static double inicioAnimacao = 0;

typedef struct {
    const char* pergunta;
    const char* alternativas[4];
    int correta;
} Pergunta;

static Pergunta perguntasFase1[] = {
    {
        "Em qual periodo terminou a Era Mesozoica?",
        {"Triassico", "Jurassico", "Cretaceo", "Permiano"},
        2
    },
    {
        "Qual cientista criou o nome Dinosauria, em 1842?",
        {"William Buckland", "Richard Owen", "Gideon Mantell", "Charles Darwin"},
        1
    }
};

static Pergunta perguntasFase2[] = {
    {
        "Qual orgao o vaso de Duamutef, com cabeca de chacal, protegia?",
        {"Figado", "Pulmoes", "Estomago", "Intestinos"},
        2
    },
    {
        "Na pesagem do coracao, ele era comparado com o que?",
        {"Um escaravelho de ouro", "A pena de Maat", "Um vaso canopico", "A coroa do farao"},
        1
    }
};

static Pergunta* perguntas = perguntasFase1;

#define TOTAL_PERGUNTAS 2

static void tocarAnimacao(int animacao) {
    animacaoAnubis = animacao;
    inicioAnimacao = al_get_time();
}

void iniciarCombate(int fase, ALLEGRO_BITMAP* cenarioFase, ALLEGRO_BITMAP* nox) {
    finalizarCombate();

    vidaNox = 100;
    vidaTrex = 100;
    perguntaAtual = 0;

    terminou = false;
    venceu = false;
    proximaFaseSolicitada = false;

    faseAtual = fase;
    cenarioBoss = cenarioFase;
    spriteNox = nox;
    perguntas = (fase == 2) ? perguntasFase2 : perguntasFase1;
    tocarAnimacao(ANUBIS_PARADO);

    if (fase == 2) {
        anubis = al_load_bitmap("anubis.png");
        if (!anubis)
            printf("Erro ao carregar anubis.png\n");
    }
    else {
        fundoCombate = al_load_bitmap("boss.jpg");
    }

    fontePergunta = al_load_ttf_font(
        "C:/Windows/Fonts/arialbd.ttf", 32, 0
    );

    fonteResposta = al_load_ttf_font(
        "C:/Windows/Fonts/arialbd.ttf", 25, 0
    );
}

void atualizarCombate(ALLEGRO_EVENT* evento) {

    if (evento->type != ALLEGRO_EVENT_MOUSE_BUTTON_DOWN)
        return;

    if (evento->mouse.button != 1)
        return;

    if (terminou) {

        if (venceu &&
            evento->mouse.x >= 760 && evento->mouse.x <= 1160 &&
            evento->mouse.y >= 530 && evento->mouse.y <= 610) {

            proximaFaseSolicitada = true;
        }

        return;
    }

    int x = evento->mouse.x;
    int y = evento->mouse.y;

    int alternativa = -1;

    if (y >= 798 && y <= 895) {
        if (x >= 78 && x <= 948)
            alternativa = 0;
        else if (x >= 967 && x <= 1841)
            alternativa = 1;
    }

    else if (y >= 908 && y <= 1010) {
        if (x >= 78 && x <= 948)
            alternativa = 2;
        else if (x >= 967 && x <= 1841)
            alternativa = 3;
    }

    if (alternativa == -1)
        return;

    if (alternativa == perguntas[perguntaAtual].correta) {
        vidaTrex -= 50;
        tocarAnimacao(ANUBIS_DANO);

        if (vidaTrex <= 0) {
            vidaTrex = 0;
            terminou = true;
            venceu = true;
            tocarAnimacao(ANUBIS_MORTE);
            return;
        }
    }
    else {
        vidaNox -= 50;
        tocarAnimacao(ANUBIS_ATAQUE);

        if (vidaNox <= 0) {
            vidaNox = 0;
            terminou = true;
            venceu = false;
            return;
        }
    }

    perguntaAtual++;

    if (perguntaAtual >= TOTAL_PERGUNTAS) {
        terminou = true;
        venceu = (vidaTrex == 0);
    }
}

static void desenharAnubis(void) {
    if (!anubis)
        return;

    double tempo = al_get_time() - inicioAnimacao;
    int frame = (int)(tempo * 10); /* 10 quadros por segundo */

    if (animacaoAnubis == ANUBIS_PARADO) {
        frame %= anubisFrames[ANUBIS_PARADO];
    }
    else if (frame >= anubisFrames[animacaoAnubis]) {
        if (animacaoAnubis == ANUBIS_MORTE) {
            frame = anubisFrames[ANUBIS_MORTE] - 1; /* fica caido */
        }
        else {
            tocarAnimacao(ANUBIS_PARADO);
            frame = 0;
        }
    }

    /* o sprite olha para a direita, por isso e espelhado */
    al_draw_scaled_bitmap(anubis,
        frame * ANUBIS_FRAME_L, animacaoAnubis * ANUBIS_FRAME_A,
        ANUBIS_FRAME_L, ANUBIS_FRAME_A,
        1130, 190, ANUBIS_FRAME_L * 3, ANUBIS_FRAME_A * 3,
        ALLEGRO_FLIP_HORIZONTAL);
}

static void desenharCaixa(float x1, float y1, float x2, float y2) {
    al_draw_filled_rounded_rectangle(x1, y1, x2, y2, 14, 14, al_map_rgb(236, 214, 165));
    al_draw_rounded_rectangle(x1, y1, x2, y2, 14, 14, al_map_rgb(120, 80, 30), 5);
}

/* A fase 1 usa o boss.jpg, que ja traz a interface desenhada.
   Na fase 2 a mesma interface e montada por codigo, nas mesmas posicoes. */
static void desenharTelaFase2(void) {
    if (cenarioBoss) {
        al_draw_scaled_bitmap(cenarioBoss,
            0, 0, al_get_bitmap_width(cenarioBoss), al_get_bitmap_height(cenarioBoss),
            0, 0, 1920, 1080, 0);
    }
    al_draw_filled_rectangle(0, 0, 1920, 1080, al_map_rgba(0, 0, 0, 120));

    if (spriteNox) {
        /* primeiro quadro do Nox, parado, olhando para o boss */
        al_draw_scaled_bitmap(spriteNox, 0, 0, 256, 360, 300, 250, 285, 400, 0);
    }

    desenharAnubis();

    /* molduras das barras de vida */
    al_draw_filled_rectangle(282, 62, 652, 153, al_map_rgba(0, 0, 0, 200));
    al_draw_filled_rectangle(1498, 62, 1850, 153, al_map_rgba(0, 0, 0, 200));
    if (fonteResposta) {
        al_draw_text(fonteResposta, al_map_rgb(255, 255, 255), 290, 76, 0, "NOX");
        al_draw_text(fonteResposta, al_map_rgb(255, 255, 255), 1842, 76, ALLEGRO_ALIGN_RIGHT, "ANUBIS");
    }

    if (!terminou) {
        desenharCaixa(78, 660, 1841, 750);
        desenharCaixa(78, 798, 948, 895);
        desenharCaixa(967, 798, 1841, 895);
        desenharCaixa(78, 908, 948, 1010);
        desenharCaixa(967, 908, 1841, 1010);
    }
    else {
        al_draw_filled_rectangle(660, 630, 1260, 710, al_map_rgba(0, 0, 0, 190));
    }
}

void desenharCombate(void) {

    if (faseAtual == 2)
        desenharTelaFase2();

    if (fundoCombate) {
        al_draw_scaled_bitmap(
            fundoCombate,
            0, 0,
            al_get_bitmap_width(fundoCombate),
            al_get_bitmap_height(fundoCombate),
            0, 0, 1920, 1080, 0
        );
    }

    al_draw_filled_rectangle(
        290, 118,
        290 + (354 * vidaNox / 100), 145,
        al_map_rgb(40, 190, 70)
    );

    al_draw_filled_rectangle(
        1506, 118,
        1506 + (336 * vidaTrex / 100), 145,
        al_map_rgb(210, 45, 45)
    );

    if (terminou) {

        const char* mensagem = venceu ?
            "VOCE VENCEU!" : "VOCE FOI DERROTADO!";

        if (fontePergunta) {
            al_draw_text(
                fontePergunta,
                al_map_rgb(255, 215, 0),
                960, 650,
                ALLEGRO_ALIGN_CENTER,
                mensagem
            );
        }

        if (venceu && fontePergunta) {
            al_draw_filled_rectangle(
                760, 530, 1160, 610,
                al_map_rgb(40, 150, 60)
            );

            al_draw_rectangle(
                760, 530, 1160, 610,
                al_map_rgb(255, 255, 255), 3
            );

            al_draw_text(
                fontePergunta,
                al_map_rgb(255, 255, 255),
                960, 550,
                ALLEGRO_ALIGN_CENTER,
                faseAtual == 1 ? "IR PARA FASE 2" : "IR PARA FASE 3"
            );
        }

        return;
    }

    Pergunta p = perguntas[perguntaAtual];

    if (fontePergunta) {
        al_draw_text(
            fontePergunta,
            al_map_rgb(30, 30, 30),
            960, 680,
            ALLEGRO_ALIGN_CENTER,
            p.pergunta
        );
    }

    if (fontePergunta) {

        for (int i = 0; i < 4; i++) {

            int posX = (i % 2 == 0) ? 520 : 1400;
            int posY = (i < 2) ? 833 : 945;

            char texto[150];

            snprintf(texto, sizeof(texto), "%c) %s", 'A' + i, p.alternativas[i]);

            al_draw_text(
                fontePergunta,
                al_map_rgb(35, 30, 35),
                posX, posY,
                ALLEGRO_ALIGN_CENTER,
                texto
            );
        }
    }
}

bool combateTerminou(void) {
    return terminou;
}

bool jogadorVenceu(void) {
    return venceu;
}

bool perdeuCombate(void) {
    return terminou && !venceu;
}

bool solicitouProximaFase(void) {
    return proximaFaseSolicitada;
}

void finalizarCombate(void) {

    if (fundoCombate)
        al_destroy_bitmap(fundoCombate);

    if (fontePergunta)
        al_destroy_font(fontePergunta);

    if (fonteResposta)
        al_destroy_font(fonteResposta);

    if (anubis)
        al_destroy_bitmap(anubis);

    fundoCombate = NULL;
    fontePergunta = NULL;
    fonteResposta = NULL;
    anubis = NULL;
}