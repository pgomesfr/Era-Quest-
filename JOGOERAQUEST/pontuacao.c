#define _CRT_SECURE_NO_WARNINGS

#include "pontuacao.h"
#include <stdio.h>

static int pontuacao = 0;
static int hiScore = 0;

void carregarHiScore(void) {
    FILE* arquivo = fopen("hiscore.txt", "r");

    if (arquivo) {
        if (fscanf(arquivo, "%d", &hiScore) != 1)
            hiScore = 0;

        fclose(arquivo);
    }
}

void salvarHiScore(void) {
    FILE* arquivo = fopen("hiscore.txt", "w");

    if (arquivo) {
        fprintf(arquivo, "%d", hiScore);
        fclose(arquivo);
    }
}

void adicionarPontos(int pontos) {
    pontuacao += pontos;

    if (pontuacao > hiScore) {
        hiScore = pontuacao;
        salvarHiScore();
    }
}

void resetarPontuacao(void) {
    pontuacao = 0;
}

int obterPontuacao(void) {
    return pontuacao;
}

int obterHiScore(void) {
    return hiScore;
}