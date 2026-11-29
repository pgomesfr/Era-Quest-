/* Fase 2: Antigo Egito */
#include "fase.h"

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

/* Area dos espinhos: um pouco menor que o desenho, para nao ser injusto */
static const Plataforma perigos[] = {
    {468, 848, 144, 37}
};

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

const DadosFase dadosFase2 = {
    "cenario2.jpeg",
    120, 885 - ALTURA_NOX,
    plataformas, (int)(sizeof(plataformas) / sizeof(plataformas[0])),
    perigos, (int)(sizeof(perigos) / sizeof(perigos[0])),
    { 1755, 385, 100, 130 }, /* portal desenhado no cenario */
    dados, (int)(sizeof(dados) / sizeof(dados[0]))
};
