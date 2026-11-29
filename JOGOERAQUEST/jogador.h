#pragma once
#include <stdbool.h>
#include <allegro5/allegro.h>

typedef struct {
    float x, y, w, h;
} Plataforma;

typedef struct {
    float x, y;
    float velocidadey;
    int frameAtual;
    int linhaAtual;
    int contadorAnimacao;
    bool pisandonochao;
    bool olharparaesquerda;
} Jogador;

#define LARGURA_NOX 64
#define ALTURA_NOX 90

bool colide(float x, float y, float w, float h, Plataforma p);
void jogadorResetar(Jogador* j, float x, float y);
void jogadorAtualizar(Jogador* j, bool esquerda, bool direita, bool pular,
    const Plataforma* plataformas, int total);
void jogadorDesenhar(const Jogador* j, ALLEGRO_BITMAP* nox);
