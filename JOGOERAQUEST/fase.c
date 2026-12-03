#include <stdio.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include "fase.h"
#include "pontuacao.h"

static ALLEGRO_BITMAP* cenario = NULL;
static ALLEGRO_BITMAP* imagens[MAX_RELIQUIAS] = { NULL };
static bool coletada[MAX_RELIQUIAS];
static const DadosFase* fase = NULL;
static int totalColetadas = 0;
static int reliquiaAberta = -1; /* -1 = nenhum painel aberto */
static int reliquiaPendente = -1; /* coletada no ar, esperando o Nox pousar */

#define PAINEL_X 360
#define PAINEL_Y 190
#define PAINEL_LARGURA 1200
#define PAINEL_ALTURA 700
#define BOTAO_X 1480
#define BOTAO_Y 205
#define BOTAO_TAMANHO 60

static Plataforma areaReliquia(int i) {
    float w = al_get_bitmap_width(imagens[i]);
    float h = al_get_bitmap_height(imagens[i]);
    Plataforma area = { fase->reliquias[i].centroX - w / 2, fase->reliquias[i].baseY - h, w, h };
    return area;
}

bool faseIniciar(const DadosFase* dados, Jogador* j) {
    faseFinalizar();
    fase = dados;

    cenario = al_load_bitmap(fase->cenario);
    if (!cenario) {
        printf("Erro ao carregar %s\n", fase->cenario);
        return false;
    }

    for (int i = 0; i < fase->totalReliquias; i++) {
        imagens[i] = al_load_bitmap(fase->reliquias[i].arquivo);
        if (!imagens[i]) {
            printf("Erro ao carregar %s\n", fase->reliquias[i].arquivo);
            return false;
        }
        coletada[i] = false;
    }

    totalColetadas = 0;
    reliquiaAberta = -1;
    reliquiaPendente = -1;
    jogadorResetar(j, fase->inicioX, fase->inicioY);
    return true;
}

ResultadoFase faseAtualizar(Jogador* j, bool esquerda, bool direita, bool pular) {
    if (reliquiaAberta >= 0)
        return FASE_CONTINUA; /* jogo pausado enquanto le */

    jogadorAtualizar(j, esquerda, direita, pular, fase->plataformas, fase->totalPlataformas);

    for (int i = 0; i < fase->totalPerigos; i++) {
        if (colide(j->x, j->y, LARGURA_NOX, ALTURA_NOX, fase->perigos[i]))
            return FASE_MORREU;
    }

    for (int i = 0; i < fase->totalReliquias; i++) {
        if (!coletada[i] && reliquiaPendente < 0 &&
            colide(j->x, j->y, LARGURA_NOX, ALTURA_NOX, areaReliquia(i))) {
            coletada[i] = true;
            totalColetadas++;
            adicionarPontos(100);
            reliquiaPendente = i;
        }
    }

    /* O painel so abre com o Nox no chao: se abrisse no meio do pulo, ele
       voltaria a cair assim que fechasse, sem tempo para desviar */
    if (reliquiaPendente >= 0) {
        if (j->pisandonochao) {
            reliquiaAberta = reliquiaPendente;
            reliquiaPendente = -1;
        }
        return FASE_CONTINUA;
    }

    /* o boss so e liberado com todas as reliquias */
    if (totalColetadas == fase->totalReliquias &&
        colide(j->x, j->y, LARGURA_NOX, ALTURA_NOX, fase->portal))
        return FASE_BOSS;

    return FASE_CONTINUA;
}

void faseClique(int mouseX, int mouseY) {
    if (reliquiaAberta >= 0 &&
        mouseX >= BOTAO_X && mouseX <= BOTAO_X + BOTAO_TAMANHO &&
        mouseY >= BOTAO_Y && mouseY <= BOTAO_Y + BOTAO_TAMANHO) {
        reliquiaAberta = -1;
    }
}

static void desenharPainel(ALLEGRO_FONT* fonte, ALLEGRO_FONT* fonteTitulo) {
    const DadosReliquia* r = &fase->reliquias[reliquiaAberta];
    ALLEGRO_COLOR branco = al_map_rgb(255, 255, 255);
    ALLEGRO_COLOR dourado = al_map_rgb(255, 215, 0);

    al_draw_filled_rectangle(0, 0, 1920, 1080, al_map_rgba(0, 0, 0, 150));
    al_draw_filled_rectangle(PAINEL_X, PAINEL_Y, PAINEL_X + PAINEL_LARGURA, PAINEL_Y + PAINEL_ALTURA, al_map_rgb(30, 30, 50));
    al_draw_rectangle(PAINEL_X, PAINEL_Y, PAINEL_X + PAINEL_LARGURA, PAINEL_Y + PAINEL_ALTURA, branco, 4);

    al_draw_text(fonteTitulo, branco, PAINEL_X + 40, PAINEL_Y + 20, 0, "Relíquia encontrada!");

    al_draw_text(fonte, dourado, PAINEL_X + 40, PAINEL_Y + 110, 0, r->subtitulo1);
    al_draw_multiline_text(fonte, branco, PAINEL_X + 40, PAINEL_Y + 155, 1100, 36, 0, r->texto1);

    al_draw_text(fonte, dourado, PAINEL_X + 40, PAINEL_Y + 385, 0, r->subtitulo2);
    al_draw_multiline_text(fonte, branco, PAINEL_X + 40, PAINEL_Y + 430, 1100, 36, 0, r->texto2);

    al_draw_text(fonte, al_map_rgb(180, 180, 180), PAINEL_X + 40, PAINEL_Y + 640, 0,
        "Leia com atenção: essas informações serão cobradas no boss. Clique no X para fechar.");

    al_draw_filled_rectangle(BOTAO_X, BOTAO_Y, BOTAO_X + BOTAO_TAMANHO, BOTAO_Y + BOTAO_TAMANHO, al_map_rgb(200, 30, 30));
    al_draw_text(fonteTitulo, branco, BOTAO_X + BOTAO_TAMANHO / 2, BOTAO_Y + 8, ALLEGRO_ALIGN_CENTER, "X");
}

void faseDesenhar(const Jogador* j, ALLEGRO_BITMAP* nox,
    ALLEGRO_FONT* fonte, ALLEGRO_FONT* fonteTitulo) {

    al_draw_scaled_bitmap(cenario,
        0, 0, al_get_bitmap_width(cenario), al_get_bitmap_height(cenario),
        0, 0, 1920, 1080, 0);

    for (int i = 0; i < fase->totalReliquias; i++) {
        if (!coletada[i]) {
            Plataforma a = areaReliquia(i);
            al_draw_bitmap(imagens[i], a.x, a.y, 0);
        }
    }

    jogadorDesenhar(j, nox);

    if (fonteTitulo && totalColetadas == fase->totalReliquias) {
        al_draw_filled_rounded_rectangle(610, 28, 1310, 90, 10, 10, al_map_rgba(0, 0, 0, 170));
        al_draw_text(fonteTitulo, al_map_rgb(255, 255, 255), 960, 36, ALLEGRO_ALIGN_CENTER,
            "Portal liberado! Vá até ele.");
    }

    if (reliquiaAberta >= 0 && fonte && fonteTitulo)
        desenharPainel(fonte, fonteTitulo);
}

ALLEGRO_BITMAP* faseCenario(void) {
    return cenario;
}

void faseFinalizar(void) {
    if (cenario) al_destroy_bitmap(cenario);
    cenario = NULL;
    fase = NULL;

    for (int i = 0; i < MAX_RELIQUIAS; i++) {
        if (imagens[i]) al_destroy_bitmap(imagens[i]);
        imagens[i] = NULL;
    }
}