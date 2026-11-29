#include <stdio.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include "fase2.h"

/* Coordenadas medidas sobre o cenario2.jpeg ja esticado para 1920x1080 */
static const Plataforma plataformas[] = {
    {0, 885, 637, 195},      /* chao da esquerda (onde ficam os espinhos) */
    {645, 792, 90, 288},     /* coluna baixa */
    {505, 658, 255, 70},     /* plataforma com correntes */
    {715, 566, 186, 60},     /* plataforma da tocha */
    {955, 680, 241, 70},     /* plataforma com pilar */
    {1153, 463, 277, 55},    /* plataforma alta do centro */
    {1432, 430, 234, 42},    /* plataforma alta da direita */
    {1462, 765, 290, 315},   /* pedestal do escaravelho alado */
    {1655, 540, 35, 45},     /* degrau do portal */
    {1690, 515, 230, 70},    /* base do portal */
    {0, 1040, 1920, 145},    /* chao do fundo */
    {-100, -200, 100, 1480}, /* parede esquerda */
    {1920, -200, 100, 1480}, /* parede direita */
    {0, -100, 1920, 100}     /* teto */
};

#define TOTAL_PLATAFORMAS (int)(sizeof(plataformas) / sizeof(plataformas[0]))

/* Area dos espinhos: um pouco menor que o desenho, para nao ser injusto */
static const Plataforma espinhos = { 468, 848, 144, 37 };

/* Area do portal desenhado no cenario */
static const Plataforma portal = { 1755, 385, 100, 130 };

typedef struct {
    const char* arquivo;
    float centroX;       /* posicao horizontal */
    float baseY;         /* topo da plataforma onde ela fica */
    const char* subtitulo1;
    const char* texto1;
    const char* subtitulo2;
    const char* texto2;
} DadosReliquia;

static const DadosReliquia dados[] = {
    {
        "reliquia_vaso.png", 1290, 463,
        "O vaso canópico",
        "Na mumificação, os egípcios retiravam alguns órgãos e os guardavam em quatro vasos: fígado, pulmões, estômago e intestinos. Cada um era protegido por um dos quatro filhos de Hórus. O coração, em geral, permanecia no corpo.",
        "O guardião com cabeça de chacal",
        "A tampa com cabeça de chacal representa Duamutef, o protetor do estômago. Ele é parecido com Anúbis, o deus com cabeça de chacal ligado à mumificação e à proteção dos mortos, mas são divindades diferentes."
    },
    {
        "reliquia_escaravelho.png", 1700, 765,
        "O escaravelho sagrado",
        "O escaravelho era um símbolo de renascimento, ligado a Khepri, o deus do sol da manhã. Como o besouro empurra uma bolinha pelo chão, os egípcios imaginavam Khepri empurrando o Sol. Amuletos de escaravelho eram colocados junto às múmias.",
        "A pesagem do coração",
        "Segundo a crença egípcia, depois da morte o coração era pesado numa balança contra a pena de Maat, deusa da verdade e da justiça, com a participação de Anúbis. Se o coração pesasse mais por causa das más ações, era devorado pelo monstro Ammit."
    }
};

#define TOTAL_RELIQUIAS 2

static ALLEGRO_BITMAP* cenario = NULL;
static ALLEGRO_BITMAP* imagens[TOTAL_RELIQUIAS] = { NULL, NULL };
static bool coletada[TOTAL_RELIQUIAS];
static int totalColetadas = 0;
static int reliquiaAberta = -1; /* -1 = nenhum painel aberto */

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
    Plataforma area = { dados[i].centroX - w / 2, dados[i].baseY - h, w, h };
    return area;
}

bool fase2Iniciar(Jogador* j) {
    fase2Finalizar();

    cenario = al_load_bitmap("cenario2.jpeg");
    if (!cenario) {
        printf("Erro ao carregar cenario2.jpeg\n");
        return false;
    }

    for (int i = 0; i < TOTAL_RELIQUIAS; i++) {
        imagens[i] = al_load_bitmap(dados[i].arquivo);
        if (!imagens[i]) {
            printf("Erro ao carregar %s\n", dados[i].arquivo);
            return false;
        }
        coletada[i] = false;
    }

    totalColetadas = 0;
    reliquiaAberta = -1;
    jogadorResetar(j, 120, 885 - ALTURA_NOX);
    return true;
}

ResultadoFase2 fase2Atualizar(Jogador* j, bool esquerda, bool direita, bool pular) {
    if (reliquiaAberta >= 0)
        return FASE2_CONTINUA; /* jogo pausado enquanto le */

    jogadorAtualizar(j, esquerda, direita, pular, plataformas, TOTAL_PLATAFORMAS);

    if (colide(j->x, j->y, LARGURA_NOX, ALTURA_NOX, espinhos))
        return FASE2_MORREU;

    for (int i = 0; i < TOTAL_RELIQUIAS; i++) {
        if (!coletada[i] &&
            colide(j->x, j->y, LARGURA_NOX, ALTURA_NOX, areaReliquia(i))) {
            coletada[i] = true;
            totalColetadas++;
            reliquiaAberta = i;
            return FASE2_CONTINUA;
        }
    }

    if (totalColetadas == TOTAL_RELIQUIAS &&
        colide(j->x, j->y, LARGURA_NOX, ALTURA_NOX, portal))
        return FASE2_BOSS;

    return FASE2_CONTINUA;
}

void fase2Clique(int mouseX, int mouseY) {
    if (reliquiaAberta >= 0 &&
        mouseX >= BOTAO_X && mouseX <= BOTAO_X + BOTAO_TAMANHO &&
        mouseY >= BOTAO_Y && mouseY <= BOTAO_Y + BOTAO_TAMANHO) {
        reliquiaAberta = -1;
    }
}

static void desenharPainel(ALLEGRO_FONT* fonte, ALLEGRO_FONT* fonteTitulo) {
    const DadosReliquia* r = &dados[reliquiaAberta];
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

void fase2Desenhar(const Jogador* j, ALLEGRO_BITMAP* nox,
    ALLEGRO_FONT* fonte, ALLEGRO_FONT* fonteTitulo) {

    al_draw_scaled_bitmap(cenario,
        0, 0, al_get_bitmap_width(cenario), al_get_bitmap_height(cenario),
        0, 0, 1920, 1080, 0);

    for (int i = 0; i < TOTAL_RELIQUIAS; i++) {
        if (!coletada[i]) {
            Plataforma a = areaReliquia(i);
            al_draw_bitmap(imagens[i], a.x, a.y, 0);
        }
    }

    jogadorDesenhar(j, nox);

    if (fonteTitulo) {
        char contador[40];
        snprintf(contador, sizeof(contador), "Relíquias: %d/%d", totalColetadas, TOTAL_RELIQUIAS);
        al_draw_filled_rounded_rectangle(810, 100, 1110, 160, 10, 10, al_map_rgba(0, 0, 0, 170));
        al_draw_text(fonteTitulo, al_map_rgb(255, 215, 0), 960, 108, ALLEGRO_ALIGN_CENTER, contador);

        if (totalColetadas == TOTAL_RELIQUIAS) {
            al_draw_filled_rounded_rectangle(610, 28, 1310, 90, 10, 10, al_map_rgba(0, 0, 0, 170));
            al_draw_text(fonteTitulo, al_map_rgb(255, 255, 255), 960, 36, ALLEGRO_ALIGN_CENTER,
                "Portal liberado! Vá até ele.");
        }
    }

    if (reliquiaAberta >= 0 && fonte && fonteTitulo)
        desenharPainel(fonte, fonteTitulo);
}

ALLEGRO_BITMAP* fase2Cenario(void) {
    return cenario;
}

void fase2Finalizar(void) {
    if (cenario) al_destroy_bitmap(cenario);
    cenario = NULL;

    for (int i = 0; i < TOTAL_RELIQUIAS; i++) {
        if (imagens[i]) al_destroy_bitmap(imagens[i]);
        imagens[i] = NULL;
    }
}
