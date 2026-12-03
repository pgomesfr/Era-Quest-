#include "fase.h"

static const Plataforma plataformas[] = {
    {0, 922, 350, 158},
    {675, 828, 88, 252},
    {525, 685, 268, 65},
    {825, 590, 115, 40},
    {995, 710, 250, 65},
    {1315, 870, 125, 210},
    {1200, 480, 290, 60},
    {1490, 445, 250, 55},
    {305, 320, 285, 55},
    {1720, 540, 200, 65},
    {-100, -200, 100, 1480},
    {1920, -200, 100, 1480},
    {0, -100, 1920, 100}
};

static const Plataforma perigos[] = {
    {645, 625, 130, 45},
    {1195, 423, 28, 45},
    {1350, 423, 98, 45},
    {0, 1050, 1920, 100}
};

static const DadosReliquia dados[] = {
    {
        "reliquia_vaso.png", 450, 320,

        "O vaso canópico",

        "Na mumificação, os egípcios retiravam alguns órgãos "
        "e os guardavam em quatro vasos: fígado, pulmões, "
        "estômago e intestinos. Cada um era protegido por "
        "um dos quatro filhos de Hórus. O coração, em geral, "
        "permanecia no corpo.",

        "O guardião com cabeça de chacal",

        "A tampa com cabeça de chacal representa Duamutef, "
        "o protetor do estômago. Ele é parecido com Anúbis, "
        "o deus com cabeça de chacal ligado à mumificação "
        "e à proteção dos mortos, mas são divindades diferentes."
    },
    {
        "reliquia_escaravelho.png", 1377, 870,

        "O escaravelho sagrado",

        "O escaravelho era um símbolo de renascimento, "
        "ligado a Khepri, o deus do sol da manhã. Como o "
        "besouro empurra uma bolinha pelo chão, os egípcios "
        "imaginavam Khepri empurrando o Sol. Amuletos de "
        "escaravelho eram colocados junto às múmias.",

        "A pesagem do coração",

        "Segundo a crença egípcia, depois da morte o coração "
        "era pesado numa balança contra a pena de Maat, "
        "deusa da verdade e da justiça, com a participação "
        "de Anúbis. Se o coração pesasse mais por causa das "
        "más ações, era devorado pelo monstro Ammit."
    }
};

const DadosFase dadosFase2 = {
    "cenario2.jpg",

    120, 922 - ALTURA_NOX,

    plataformas,
    (int)(sizeof(plataformas) / sizeof(plataformas[0])),

    perigos,
    (int)(sizeof(perigos) / sizeof(perigos[0])),

    {1820, 350, 100, 190},

    dados,
    (int)(sizeof(dados) / sizeof(dados[0]))
};