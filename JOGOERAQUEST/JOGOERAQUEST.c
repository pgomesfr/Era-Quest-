#include <stdio.h>
#include <stdbool.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include "combate.h"
#include "menu.h"
#include "gameover.h"
#include "jogador.h"
#include "fase2.h"

/* Para testar: mude para 2 e o botao JOGAR abre direto a fase 2.
   Antes de entregar, volte para 1. */
#define FASE_INICIAL 1

static Plataforma plataformas[] = {
    {342, 385, 289, 85},
    {829, 310, 288, 85},
    {1272, 470, 264, 80},
    {503, 640, 295, 85},
    {1542, 640, 288, 85},
    {0, 1000, 1920, 145},
    {-100, -200, 100, 1480},
    {1920, -200, 100, 1480},
    {0, -100, 1920, 100}
};

#define TOTAL_PLATAFORMAS (int)(sizeof(plataformas) / sizeof(plataformas[0]))
#define PLATAFORMA_RELIQUIA 4
#define LARGURA_RELIQUIA 100

int main() {
    al_init();
    al_init_primitives_addon();
    al_init_image_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_install_keyboard();
    al_install_mouse();

    ALLEGRO_DISPLAY* display = al_create_display(1920, 1080);
    al_set_window_title(display, "Era Quest");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);

    ALLEGRO_EVENT_QUEUE* fila = al_create_event_queue();
    al_register_event_source(fila, al_get_display_event_source(display));
    al_register_event_source(fila, al_get_keyboard_event_source());
    al_register_event_source(fila, al_get_mouse_event_source());
    al_register_event_source(fila, al_get_timer_event_source(timer));

    /* So ficam na memoria as imagens da fase em uso */
    ALLEGRO_BITMAP* cenario = al_load_bitmap("cenario.jpeg");
    ALLEGRO_BITMAP* nox = al_load_bitmap("nox.png");
    ALLEGRO_BITMAP* reliquia = al_load_bitmap("reliquia.png");
    ALLEGRO_BITMAP* icone = al_load_bitmap("era_quest.ico");
    ALLEGRO_BITMAP* imagemMenu = NULL;

    if (icone) {
        al_set_display_icon(display, icone);
        al_destroy_bitmap(icone);
    }

    ALLEGRO_FONT* fonte = al_load_ttf_font("C:/Windows/Fonts/arial.ttf", 30, 0);
    ALLEGRO_FONT* fonteTitulo = al_load_ttf_font("C:/Windows/Fonts/arialbd.ttf", 40, 0);

    /* Menu e game over sao telas grandes: so ficam carregados enquanto aparecem */
    imagemMenu = al_load_bitmap("menu.png");

    if (!imagemMenu) {
        printf("Erro ao carregar menu.png\n");
        return -1;
    }

    TelaGameOver gameover = { 0 };
    bool gameoverCarregado = false;

    Jogador jogador;
    jogadorResetar(&jogador, 200, 1000 - ALTURA_NOX);

    float reliquiaOriginalLargura = 0;
    float reliquiaOriginalAltura = 0;
    float reliquiaLargura = LARGURA_RELIQUIA;
    float reliquiaAltura = 0;
    float reliquiaX = 0;
    float reliquiaY = 0;
    bool reliquiaColetada = false;

    if (reliquia) {
        Plataforma base = plataformas[PLATAFORMA_RELIQUIA];
        reliquiaOriginalLargura = al_get_bitmap_width(reliquia);
        reliquiaOriginalAltura = al_get_bitmap_height(reliquia);
        reliquiaAltura = reliquiaOriginalAltura * (reliquiaLargura / reliquiaOriginalLargura);
        reliquiaX = base.x + (base.w - reliquiaLargura) / 2;
        reliquiaY = base.y - reliquiaAltura;
    }

    Plataforma portal = { 1600, 800, 190, 200 };

    float painelX = 360;
    float painelY = 190;
    float painelLargura = 1200;
    float painelAltura = 700;

    float botaoX = 1480;
    float botaoY = 205;
    float botaoTamanho = 60;

    bool noMenu = true;
    bool mostrandoInfo = false;
    bool portalLiberado = false;
    bool naTelaBoss = false;
    bool naFase2 = false;
    bool naFase3 = false;
    bool naGameOver = false;

    bool isRodando = true;

    al_start_timer(timer);

    while (isRodando) {
        ALLEGRO_EVENT evento;
        al_wait_for_event(fila, NULL);
        while (al_get_next_event(fila, &evento)) {

            if (naGameOver &&
                evento.type != ALLEGRO_EVENT_DISPLAY_CLOSE &&
                !(evento.type == ALLEGRO_EVENT_KEY_DOWN && evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)) {

                if (gameoverCarregado && gameover_evento(&gameover, &evento)) {
                    naGameOver = false;
                    noMenu = true;
                    mostrandoInfo = false;
                    portalLiberado = false;
                    reliquiaColetada = false;
                    naTelaBoss = false;
                    naFase2 = false;
                    naFase3 = false;
                    fase2Finalizar();
                    if (!cenario) cenario = al_load_bitmap("cenario.jpeg");
                    if (!reliquia) reliquia = al_load_bitmap("reliquia.png");
                    jogadorResetar(&jogador, 200, 1000 - ALTURA_NOX);

                    gameover_destroy(&gameover);
                    gameoverCarregado = false;
                    imagemMenu = al_load_bitmap("menu.png");
                    if (!imagemMenu) {
                        printf("Erro ao carregar menu.png\n");
                        isRodando = false;
                    }
                }
                continue;
            }

            if (evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
                isRodando = false;
            }
            else if (evento.type == ALLEGRO_EVENT_KEY_DOWN &&
                evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                isRodando = false;
            }
            else if (evento.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {

                if (noMenu) {

                    int opcao = clicarMenu(evento.mouse.x, evento.mouse.y);

                    if (opcao == 1) {
                        noMenu = false;
                        al_destroy_bitmap(imagemMenu);
                        imagemMenu = NULL;
                        if (FASE_INICIAL == 2) {
                            naFase2 = fase2Iniciar(&jogador);
                            isRodando = naFase2;
                        }
                    }
                    else if (opcao == 3) {
                        isRodando = false;
                    }

                }
                else if (mostrandoInfo &&
                    evento.mouse.x >= botaoX && evento.mouse.x <= botaoX + botaoTamanho &&
                    evento.mouse.y >= botaoY && evento.mouse.y <= botaoY + botaoTamanho) {

                    mostrandoInfo = false;
                    portalLiberado = true;

                }
                else if (naTelaBoss) {

                    atualizarCombate(&evento);

                    if (solicitouProximaFase()) {
                        naTelaBoss = false;
                        finalizarCombate();

                        if (!naFase2) {
                            /* terminou a fase 1: libera as imagens dela */
                            if (cenario) al_destroy_bitmap(cenario);
                            if (reliquia) al_destroy_bitmap(reliquia);
                            cenario = NULL;
                            reliquia = NULL;
                            naFase2 = fase2Iniciar(&jogador);
                            isRodando = naFase2;
                        }
                        else {
                            naFase2 = false;
                            naFase3 = true;
                            fase2Finalizar();
                        }
                    }
                    else if (perdeuCombate()) {
                        naTelaBoss = false;
                        naGameOver = true;
                        finalizarCombate();
                    }
                }
                else if (naFase2) {
                    fase2Clique(evento.mouse.x, evento.mouse.y);
                }
            }
            else if (evento.type == ALLEGRO_EVENT_TIMER) {
                if (!noMenu && !mostrandoInfo && !naTelaBoss && !naFase3 && !naGameOver) {
                    ALLEGRO_KEYBOARD_STATE teclado;
                    al_get_keyboard_state(&teclado);

                    bool esquerda = al_key_down(&teclado, ALLEGRO_KEY_LEFT);
                    bool direita = al_key_down(&teclado, ALLEGRO_KEY_RIGHT);
                    bool pular = al_key_down(&teclado, ALLEGRO_KEY_UP);

                    if (naFase2) {
                        ResultadoFase2 resultado = fase2Atualizar(&jogador, esquerda, direita, pular);

                        if (resultado == FASE2_MORREU) {
                            naGameOver = true;
                        }
                        else if (resultado == FASE2_BOSS) {
                            naTelaBoss = true;
                            iniciarCombate(2, fase2Cenario(), nox);
                        }
                    }
                    else {
                        jogadorAtualizar(&jogador, esquerda, direita, pular,
                            plataformas, TOTAL_PLATAFORMAS);

                        if (reliquia && !reliquiaColetada) {
                            Plataforma areaReliquia = { reliquiaX, reliquiaY, reliquiaLargura, reliquiaAltura };
                            if (colide(jogador.x, jogador.y, LARGURA_NOX, ALTURA_NOX, areaReliquia)) {
                                reliquiaColetada = true;
                                mostrandoInfo = true;
                            }
                        }

                        if (portalLiberado && colide(jogador.x, jogador.y, LARGURA_NOX, ALTURA_NOX, portal)) {
                            naTelaBoss = true;
                            iniciarCombate(1, NULL, nox);
                        }
                    }
                }
            }
        }

        if (naGameOver && !gameoverCarregado) {
            fase2Finalizar(); /* libera a fase antes de carregar a proxima tela */
            gameoverCarregado = gameover_init(&gameover, "gameover.jpeg", 1920, 1080);
            if (!gameoverCarregado) {
                printf("Erro ao carregar gameover.jpeg\n");
                break;
            }
        }

        if (noMenu) {

            desenharMenu(imagemMenu);

        }
        else if (naGameOver) {

            gameover_desenhar(&gameover);

        }
        else if (naTelaBoss) {

            desenharCombate();
        }
        else if (naFase2) {

            fase2Desenhar(&jogador, nox, fonte, fonteTitulo);
        }
        else if (naFase3) {

            al_clear_to_color(al_map_rgb(0, 0, 0));
            al_draw_text(fonteTitulo, al_map_rgb(255, 215, 0), 960, 520,
                ALLEGRO_ALIGN_CENTER, "Fase 3: Grécia Antiga (em construção)");
        }
        else {
            al_clear_to_color(al_map_rgb(0, 0, 0));

            if (cenario) {
                al_draw_scaled_bitmap(cenario,
                    0, 0, al_get_bitmap_width(cenario), al_get_bitmap_height(cenario),
                    0, 0, 1920, 1080, 0);
            }

            if (reliquia && !reliquiaColetada) {
                al_draw_scaled_bitmap(reliquia,
                    0, 0, reliquiaOriginalLargura, reliquiaOriginalAltura,
                    reliquiaX, reliquiaY, reliquiaLargura, reliquiaAltura, 0);
            }

            jogadorDesenhar(&jogador, nox);

            if (portalLiberado) {
                al_draw_text(fonteTitulo, al_map_rgb(255, 255, 255), 960, 40, ALLEGRO_ALIGN_CENTER, "Portal liberado! Vá até ele.");
            }

            if (mostrandoInfo) {
                al_draw_filled_rectangle(0, 0, 1920, 1080, al_map_rgba(0, 0, 0, 150));
                al_draw_filled_rectangle(painelX, painelY, painelX + painelLargura, painelY + painelAltura, al_map_rgb(30, 30, 50));
                al_draw_rectangle(painelX, painelY, painelX + painelLargura, painelY + painelAltura, al_map_rgb(255, 255, 255), 4);

                al_draw_text(fonteTitulo, al_map_rgb(255, 255, 255), painelX + 40, painelY + 20, 0, "Relíquia encontrada!");

                al_draw_text(fonte, al_map_rgb(255, 215, 0), painelX + 40, painelY + 110, 0,
                    "O fim dos dinossauros");
                al_draw_multiline_text(fonte, al_map_rgb(255, 255, 255), painelX + 40, painelY + 155, 1100, 36, 0,
                    "Os dinossauros viveram na Era Mesozoica. Essa era terminou no período Cretáceo, há cerca de 66 milhões de anos, quando um meteoro gigante atingiu a Terra onde hoje fica o México (cratera de Chicxulub). O impacto causou incêndios, nuvens de poeira e um grande esfriamento do clima, e a maioria dos dinossauros foi extinta.");

                al_draw_text(fonte, al_map_rgb(255, 215, 0), painelX + 40, painelY + 385, 0,
                    "A descoberta dos dinossauros");
                al_draw_multiline_text(fonte, al_map_rgb(255, 255, 255), painelX + 40, painelY + 430, 1100, 36, 0,
                    "Fósseis desses animais já existiam, mas só no início do século XIX os cientistas entenderam o que eram. Em 1824, o inglês William Buckland descreveu o Megalosaurus e, em 1825, Gideon Mantell descreveu o Iguanodon. Em 1842, o cientista Richard Owen criou o nome Dinosauria, que significa lagartos terríveis.");

                al_draw_text(fonte, al_map_rgb(180, 180, 180), painelX + 40, painelY + 640, 0,
                    "Leia com atenção: essas informações serão cobradas no boss. Clique no X para fechar.");

                al_draw_filled_rectangle(botaoX, botaoY, botaoX + botaoTamanho, botaoY + botaoTamanho, al_map_rgb(200, 30, 30));
                al_draw_text(fonteTitulo, al_map_rgb(255, 255, 255), botaoX + botaoTamanho / 2, botaoY + 8, ALLEGRO_ALIGN_CENTER, "X");
            }
        }

        al_flip_display();
    }
    finalizarCombate();
    fase2Finalizar();

    gameover_destroy(&gameover);

    if (cenario) al_destroy_bitmap(cenario);
    if (nox) al_destroy_bitmap(nox);
    if (reliquia) al_destroy_bitmap(reliquia);
    if (fonte) al_destroy_font(fonte);
    if (fonteTitulo) al_destroy_font(fonteTitulo);
    if (imagemMenu) al_destroy_bitmap(imagemMenu);
    al_destroy_timer(timer);
    al_destroy_event_queue(fila);
    al_destroy_display(display);

    return 0;
}