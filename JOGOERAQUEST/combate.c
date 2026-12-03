#include <stdio.h>
#include <stdbool.h>
#include "combate.h"
#include "pontuacao.h"
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>

static ALLEGRO_BITMAP* fundoCombate = NULL;
static ALLEGRO_FONT* fontePergunta = NULL;
static ALLEGRO_FONT* fonteResposta = NULL;

static int vidaNox = 100;
static int vidaBoss = 100;

static int perguntaAtual = 0;

static bool terminou = false;
static bool venceu = false;
static bool proximaFaseSolicitada = false;

static int faseAtual = 1;
static ALLEGRO_BITMAP* spriteBoss = NULL;
static ALLEGRO_BITMAP* cenarioBoss = NULL; /* pertence a fase, nao destruir aqui */
static ALLEGRO_BITMAP* noxCombate = NULL;
static ALLEGRO_BITMAP* spriteNox = NULL;   /* pertence ao main, nao destruir aqui */

/* Bosses animados. Cada linha do sprite sheet e uma animacao. */
enum { BOSS_PARADO, BOSS_ATAQUE, BOSS_DANO, BOSS_MORTE };

typedef struct {
    const char* nome;
    const char* arquivo;
    int frameLargura, frameAltura;
    int frames[4];      /* quantidade de quadros por animacao */
    float x, y, escala; /* posicao e tamanho na tela */
} Chefe;

/* T-Rex: dimensoes e quadros provisórios, ajustar ao sprite sheet final. */
static const Chefe trex = { "T-REX", "trex.png", 256, 192, { 4, 4, 4, 4 }, 1050, 170, 2.5f };
static const Chefe anubis = { "ANUBIS", "anubis.png", 210, 150, { 9, 9, 3, 6 }, 1130, 190, 3.0f };
static const Chefe zeus = { "ZEUS", "zeus.png", 128, 128, { 4, 4, 4, 4 }, 1100, 230, 3.45f };

static const Chefe* chefe = &anubis;
static int animacaoBoss = BOSS_PARADO;
static double inicioAnimacao = 0;
static int animacaoNox = BOSS_PARADO;
static double inicioAnimacaoNox = 0;

static void tocarAnimacaoNox(int animacao) {
    animacaoNox = animacao;
    inicioAnimacaoNox = al_get_time();
}

typedef struct {
    const char* pergunta;
    const char* alternativas[4];
    int correta;
} Pergunta;

static Pergunta perguntasFase1[] = {
    { "Em qual era viveram os dinossauros?",
      {"Cenozoica", "Mesozoica", "Paleozoica", "Era do Gelo"}, 1 },
    { "O que atingiu a Terra e causou a extincao dos dinossauros?",
      {"Um meteoro", "Um raio", "Um tornado", "Uma enchente"}, 0 },
    { "Em qual pais fica a cratera de Chicxulub?",
      {"Brasil", "Egito", "Mexico", "Grecia"}, 2 },
    { "O que significa o nome Dinosauria?",
      {"Animais gigantes", "Repteis voadores", "Monstros antigos", "Lagartos terriveis"}, 3 }
};

static Pergunta perguntasFase2[] = {
    { "Qual orgao o vaso de Duamutef protegia?",
      {"Figado", "Pulmoes", "Estomago", "Intestinos"}, 2 },
    { "Na pesagem do coracao, ele era comparado com o que?",
      {"Um escaravelho de ouro", "A pena de Maat", "Um vaso canopico", "A coroa do farao"}, 1 },
    { "Qual animal era representado na cabeca de Duamutef?",
      {"Chacal", "Falcao", "Leao", "Crocodilo"}, 0 },
    { "Qual parte do corpo era pesada no ritual egipcio?",
      {"Estomago", "Pulmao", "Figado", "Coracao"}, 3 }
};

/* Seis perguntas sobre as reliquias da fase 3 */
static Pergunta perguntasFase3[] = {
    {
        "Na tecnica das figuras negras, como as figuras aparecem no vaso?",
        {"Brancas sobre fundo preto", "Pretas sobre a argila avermelhada", "Douradas sobre fundo azul", "Verdes sobre fundo branco"},
        1
    },
    {
        "Como se chamava a formacao em que os hoplitas lutavam lado a lado?",
        {"Legiao", "Cavalaria", "Falange", "Frota"},
        2
    },
    {
        "O gladio, encontrado na fase, era a espada curta de quais soldados?",
        {"Romanos", "Egipcios", "Persas", "Vikings"},
        0
    },
    { "Qual era a cor da argila nos vasos de figuras negras?",
      {"Azul", "Avermelhada", "Verde", "Branca"}, 1 },
    { "Como os hoplitas se posicionavam na falange?",
      {"Separados", "Em barcos", "Lado a lado", "A cavalo"}, 2 },
    { "Que tipo de arma era o gladio?",
      {"Uma lanca", "Um arco", "Um machado", "Uma espada curta"}, 3 }
};

static Pergunta* perguntas = perguntasFase1;
static int totalPerguntas = 4;

/* Fases 1 e 2: dois acertos/erros; fase 3: tres. */
static int dano(void) {
    if (faseAtual <= 2) return 50;
    return 34; /* tres respostas esgotam 100 de vida */
}

static void tocarAnimacao(int animacao) {
    animacaoBoss = animacao;
    inicioAnimacao = al_get_time();
}

void iniciarCombate(int fase, ALLEGRO_BITMAP* cenarioFase, ALLEGRO_BITMAP* nox) {
    finalizarCombate();

    vidaNox = 100;
    vidaBoss = 100;
    perguntaAtual = 0;

    terminou = false;
    venceu = false;
    proximaFaseSolicitada = false;

    faseAtual = fase;
    cenarioBoss = cenarioFase;
    spriteNox = nox;
    if (fase == 3) {
        perguntas = perguntasFase3;
        totalPerguntas = 6;
        chefe = &zeus;
    }
    else {
        perguntas = (fase == 2) ? perguntasFase2 : perguntasFase1;
        totalPerguntas = 4;
        chefe = (fase == 1) ? &trex : &anubis;
    }
    tocarAnimacao(BOSS_PARADO);
    tocarAnimacaoNox(BOSS_PARADO);

    {
        noxCombate = al_load_bitmap("noxCombate.png");
        if (noxCombate) {
            printf("Nox carregado: %d x %d\n",
                al_get_bitmap_width(noxCombate), al_get_bitmap_height(noxCombate));
        }
        else {
            printf("Erro ao carregar noxCombate.png\n");
        }
    }
    if (fase == 1) {
        fundoCombate = al_load_bitmap("cenarioBoss1.jpg");
        if (!fundoCombate)
            fundoCombate = al_load_bitmap("cenarioBoss1.png");
        if (!fundoCombate)
            printf("Erro ao carregar cenarioBoss1.jpg ou .png\n");

        /* Opcional ate o sprite sheet final estar pronto. */
        spriteBoss = al_load_bitmap(trex.arquivo);
        if (spriteBoss && (al_get_bitmap_width(spriteBoss) != 1024 ||
            al_get_bitmap_height(spriteBoss) != 768)) {
            al_destroy_bitmap(spriteBoss);
            spriteBoss = NULL;
            printf("trex.png: ajustar dimensoes do sprite sheet\n");
        }
    }
    else {
        if (fase == 2) {
            fundoCombate = al_load_bitmap("cenarioBoss2.jpg");
            if (!fundoCombate) printf("Erro ao carregar cenarioBoss2.jpg\n");
        }
        if (fase == 3) {
            fundoCombate = al_load_bitmap("cenarioBoss3.jpg");
            if (!fundoCombate) printf("Erro ao carregar cenarioBoss3.jpg\n");
        }
        spriteBoss = al_load_bitmap(chefe->arquivo);
        if (!spriteBoss)
            printf("Erro ao carregar %s\n", chefe->arquivo);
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

    /* Aguarda o fim das animacoes antes de aceitar outro clique. */
    {
        double agora = al_get_time();
        if (noxCombate && animacaoNox != BOSS_PARADO &&
            agora - inicioAnimacaoNox < 4.0 / 8.0)
            return;
        if (spriteBoss && animacaoBoss != BOSS_PARADO &&
            agora - inicioAnimacao < chefe->frames[animacaoBoss] / 10.0)
            return;
    }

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
        adicionarPontos(200);
        tocarAnimacaoNox(BOSS_ATAQUE);
        vidaBoss -= dano();
        tocarAnimacao(BOSS_DANO);

        if (vidaBoss <= 0) {
            vidaBoss = 0;
            terminou = true;
            venceu = true;
            tocarAnimacao(BOSS_MORTE);
            return;
        }
    }
    else {
        tocarAnimacaoNox(BOSS_DANO);
        vidaNox -= dano();
        tocarAnimacao(BOSS_ATAQUE);

        if (vidaNox <= 0) {
            vidaNox = 0;
            tocarAnimacaoNox(BOSS_MORTE);
            terminou = true;
            venceu = false;
            return;
        }
    }

    perguntaAtual++;

    if (perguntaAtual >= totalPerguntas) {
        terminou = true;
        venceu = (vidaBoss == 0);
    }
}

static void desenharBoss(void) {
    if (!spriteBoss)
        return;

    double tempo = al_get_time() - inicioAnimacao;
    float velocidade = ((faseAtual == 1 || faseAtual == 3) && animacaoBoss == BOSS_PARADO) ? 4.0f : 10.0f;
    int frame = (int)(tempo * velocidade);

    if (animacaoBoss == BOSS_PARADO) {
        frame %= chefe->frames[BOSS_PARADO];
    }
    else if (frame >= chefe->frames[animacaoBoss]) {
        if (animacaoBoss == BOSS_MORTE) {
            frame = chefe->frames[BOSS_MORTE] - 1; /* fica caido */
        }
        else {
            tocarAnimacao(BOSS_PARADO);
            frame = 0;
        }
    }

    /* o sprite olha para a direita, por isso e espelhado */
    al_draw_scaled_bitmap(spriteBoss,
        frame * chefe->frameLargura, animacaoBoss * chefe->frameAltura,
        chefe->frameLargura, chefe->frameAltura,
        chefe->x, chefe->y,
        chefe->frameLargura * chefe->escala, chefe->frameAltura * chefe->escala,
        faseAtual == 1 ? 0 : ALLEGRO_FLIP_HORIZONTAL);
}

static void desenharNoxCombate(void) {
    if (!noxCombate) return;
    float velocidade = animacaoNox == BOSS_PARADO ? 4.0f : 8.0f;
    int frame = (int)((al_get_time() - inicioAnimacaoNox) * velocidade);
    if (animacaoNox == BOSS_PARADO) {
        frame %= 4;
    }
    else if (frame >= 4) {
        if (animacaoNox == BOSS_MORTE) frame = 3;
        else {
            tocarAnimacaoNox(BOSS_PARADO);
            frame = 0;
        }
    }
    int largura = al_get_bitmap_width(noxCombate) / 4;
    int altura = al_get_bitmap_height(noxCombate) / 4;
    float escala = 240.0f / altura;
    float larguraTela = largura * escala;
    al_draw_scaled_bitmap(noxCombate, frame * largura, animacaoNox * altura,
        largura, altura, 450 - larguraTela / 2, faseAtual == 1 ? 390 : (faseAtual == 2 ? 410 : 420), larguraTela, 240, 0);
}

static void desenharCaixa(float x1, float y1, float x2, float y2) {
    al_draw_filled_rounded_rectangle(x1, y1, x2, y2, 14, 14, al_map_rgb(236, 214, 165));
    al_draw_rounded_rectangle(x1, y1, x2, y2, 14, 14, al_map_rgb(120, 80, 30), 5);
}

/* Interface compartilhada pelas tres fases. */
static void desenharTelaBoss(void) {
    ALLEGRO_BITMAP* fundo = (fundoCombate) ? fundoCombate : cenarioBoss;
    if (faseAtual == 1)
        al_clear_to_color(al_map_rgb(0, 0, 0));
    if (fundo) {
        al_draw_scaled_bitmap(fundo,
            0, 0, al_get_bitmap_width(fundo), al_get_bitmap_height(fundo),
            0, 0, 1920, 1080, 0);
    }
    al_draw_filled_rectangle(0, 0, 1920, 1080, al_map_rgba(0, 0, 0, 120));

    if (noxCombate) {
        desenharNoxCombate();
    }
    else if (spriteNox) {
        /* primeiro quadro do Nox, parado, olhando para o boss */
        al_draw_scaled_bitmap(spriteNox, 0, 0, 256, 360, 300, 250, 285, 400, 0);
    }

    desenharBoss();

    /* molduras das barras de vida */
    al_draw_filled_rectangle(282, 62, 652, 153, al_map_rgba(0, 0, 0, 200));
    al_draw_filled_rectangle(1498, 62, 1850, 153, al_map_rgba(0, 0, 0, 200));
    if (fonteResposta) {
        al_draw_text(fonteResposta, al_map_rgb(255, 255, 255), 290, 76, 0, "NOX");
        al_draw_text(fonteResposta, al_map_rgb(255, 255, 255), 1842, 76, ALLEGRO_ALIGN_RIGHT, chefe->nome);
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

    desenharTelaBoss();

    al_draw_filled_rectangle(
        290, 118,
        290 + (354 * vidaNox / 100), 145,
        al_map_rgb(40, 190, 70)
    );

    al_draw_filled_rectangle(
        1506, 118,
        1506 + (336 * vidaBoss / 100), 145,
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
                faseAtual == 1 ? "IR PARA FASE 2" :
                faseAtual == 2 ? "IR PARA FASE 3" : "CONTINUAR"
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
    if (noxCombate && terminou && !venceu &&
        animacaoNox == BOSS_MORTE && al_get_time() - inicioAnimacaoNox < 0.65)
        return false;
    return terminou && !venceu;
}

bool solicitouProximaFase(void) {
    return proximaFaseSolicitada;
}

void finalizarCombate(void) {

    if (noxCombate) al_destroy_bitmap(noxCombate);
    noxCombate = NULL;

    if (fundoCombate)
        al_destroy_bitmap(fundoCombate);

    if (fontePergunta)
        al_destroy_font(fontePergunta);

    if (fonteResposta)
        al_destroy_font(fonteResposta);

    if (spriteBoss)
        al_destroy_bitmap(spriteBoss);

    fundoCombate = NULL;
    fontePergunta = NULL;
    fonteResposta = NULL;
    spriteBoss = NULL;
}