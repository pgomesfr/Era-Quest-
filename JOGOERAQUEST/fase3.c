/* Fase 3: Grecia Antiga */
#include "fase.h"

/* Coordenadas medidas sobre o cenario3.jpg ja esticado para 1920x1080.
   Nao existe chao no fundo: quem cai vai para a lava. */
static const Plataforma plataformas[] = {
    {0, 825, 306, 255},      /* escada da esquerda (inicio) */
    {306, 877, 92, 203},     /* degrau */
    {314, 935, 263, 145},    /* base com espinhos */
    {0, 565, 226, 60},       /* sacada da tocha */
    {235, 610, 325, 60},     /* coluna da esquerda */
    {578, 312, 322, 68},     /* plataforma mais alta, com espinhos */
    {804, 545, 285, 68},     /* plataforma do meio, com espinhos */
    {778, 880, 312, 200},    /* base do meio */
    /* as medidas das 3 abaixo deixam o Nox passar entre elas (ele mede 64x90) */
    {1136, 420, 430, 64},    /* plataforma larga da direita */
    {1148, 750, 342, 50},    /* plataforma baixa, cheia de espinhos */
    {1232, 800, 170, 280},   /* coluna dela */
    {1533, 882, 387, 198},   /* base da direita */
    {1600, 582, 320, 68},    /* base do portal */
    {-100, -200, 100, 1480}, /* parede esquerda */
    {1920, -200, 100, 1480}, /* parede direita */
    {0, -100, 1920, 100}     /* teto */
};

/* Areas que matam: um pouco menores que o desenho, para nao ser injusto */
static const Plataforma perigos[] = {
    {400, 898, 118, 37},     /* espinhos da base esquerda */
    {636, 276, 120, 36},     /* espinhos da plataforma alta */
    {926, 509, 131, 36},     /* espinhos da plataforma do meio */
    {1209, 714, 237, 36},    /* espinhos da plataforma baixa */
    {0, 1020, 1920, 400}     /* lava */
};

static const DadosReliquia dados[] = {
    {
        "reliquia_anfora.png", 842, 312,
        "A ânfora",
        "A ânfora era um vaso com duas alças, usado para guardar e transportar produtos como azeite e vinho. Muitas eram decoradas com cenas de deuses, de heróis e do dia a dia.",
        "A técnica das figuras negras",
        "Nessa técnica, as figuras aparecem em preto sobre o fundo avermelhado da argila, e os detalhes são riscados na pintura. Ela surgiu em Corinto e teve grande destaque em Atenas."
    },
    {
        "reliquia_capacete.png", 1360, 420,
        "O capacete coríntio",
        "Feito de bronze, o capacete coríntio protegia a cabeça e boa parte do rosto, com aberturas para os olhos e a boca. Era usado pelos hoplitas, soldados que lutavam a pé pelas cidades gregas.",
        "A falange",
        "Os hoplitas lutavam lado a lado em uma formação chamada falange. O escudo de cada soldado ajudava a proteger o companheiro ao lado, por isso a união do grupo era essencial."
    },
    {
        "reliquia_gladio.png", 1640, 882,
        "Uma espada que veio de Roma",
        "Esta arma é um gládio, a espada curta dos soldados romanos. Repare na águia, um símbolo de Roma. A principal arma do hoplita grego era a lança, e uma de suas espadas era chamada de xifos.",
        "Roma conquista a Grécia",
        "Em 146 a.C., os romanos destruíram a cidade de Corinto, um marco do domínio de Roma sobre a Grécia. Mesmo depois da conquista, a cultura grega influenciou muito os romanos."
    }
};

const DadosFase dadosFase3 = {
    "cenario3.jpg",
    232, 825 - ALTURA_NOX,
    plataformas, (int)(sizeof(plataformas) / sizeof(plataformas[0])),
    perigos, (int)(sizeof(perigos) / sizeof(perigos[0])),
    { 1765, 450, 80, 132 }, /* portal desenhado no cenario */
    dados, (int)(sizeof(dados) / sizeof(dados[0]))
};
