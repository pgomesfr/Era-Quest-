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
#include "fase.h"
#include "objetivos.h"
#include "audio.h"
#include "pontuacao.h"

/* Para testar: mude para 2 ou 3 e o botao JOGAR abre direto nessa fase.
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

/* Entra na fase 2 ou 3. Retorna o numero da fase ou 0 se faltar algum arquivo. */
static int entrarFase(int numero, Jogador* j) {
    const DadosFase* dados = (numero == 2) ? &dadosFase2 : &dadosFase3;
    return faseIniciar(dados, j) ? numero : 0;
}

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
    ALLEGRO_BITMAP* cenario = NULL;
    ALLEGRO_BITMAP* nox = NULL;
    ALLEGRO_BITMAP* reliquia = NULL;
    ALLEGRO_BITMAP* icone = al_load_bitmap("era_quest.ico");
    ALLEGRO_BITMAP* imagemMenu = NULL;

    if (icone) {
        al_set_display_icon(display, icone);
        al_destroy_bitmap(icone);
    }
    if (!iniciarAudio()) {
        printf("Erro ao iniciar o audio!\n");
    }
    carregarHiScore();

    ALLEGRO_FONT* fonte = al_load_ttf_font("C:/Windows/Fonts/arial.ttf", 30, 0);
    ALLEGRO_FONT* fonteScore = al_load_ttf_font("C:/Windows/Fonts/arial.ttf", 22, 0);
    ALLEGRO_FONT* fonteTitulo = al_load_ttf_font("C:/Windows/Fonts/arialbd.ttf", 40, 0);

    /* Menu e game over sao telas grandes: so ficam carregados enquanto aparecem */
    imagemMenu = al_load_bitmap("menu.png");

    if (!imagemMenu) {
        printf("Erro ao carregar menu.png\n");
        return -1;
    }

    /* A mesma estrutura serve para o game over e para a vitoria:
       as duas sao uma imagem com um botao que volta ao menu */
    TelaGameOver telaFim = { 0 };
    bool telaFimCarregada = false;

    Jogador jogador;
    jogadorResetar(&jogador, 200, 1000 - ALTURA_NOX);

    float reliquiaOriginalLargura = 0;
    float reliquiaOriginalAltura = 0;
    float reliquiaLargura = LARGURA_RELIQUIA;
    float reliquiaAltura = 0;
    float reliquiaX = 0;
    float reliquiaY = 0;
    bool reliquiaColetada = false;


    Plataforma portal = { 1600, 800, 190, 200 };

    float painelX = 360;
    float painelY = 190;
    float painelLargura = 1200;
    float painelAltura = 700;

    float botaoX = 1480;
    float botaoY = 205;
    float botaoTamanho = 60;

    bool noMenu = true;
    bool naTelaSobre = false;
    bool mostrandoInfo = false;
    bool mostrandoObjetivos = false;
    bool portalLiberado = false;
    bool naTelaBoss = false;
    int faseExtra = 0; /* 0 = fase 1; 2 ou 3 = fases seguintes */
    bool naVitoria = false;
    bool naGameOver = false;

    bool isRodando = true;

    al_start_timer(timer);

    while (isRodando) {
        ALLEGRO_EVENT evento;
        bool redesenhar = false;
        al_wait_for_event(fila, &evento);
        do {
            if (evento.type == ALLEGRO_EVENT_TIMER ||
                evento.type == ALLEGRO_EVENT_DISPLAY_EXPOSE)
                redesenhar = true;

            if ((naGameOver || naVitoria) &&
                evento.type != ALLEGRO_EVENT_DISPLAY_CLOSE &&
                !(evento.type == ALLEGRO_EVENT_KEY_DOWN && evento.keyboard.keycode == ALLEGRO_KEY_ESCAPE)) {

                if (telaFimCarregada && gameover_evento(&telaFim, &evento)) {
                    naGameOver = false;
                    naVitoria = false;
                    noMenu = true;
                    mostrandoInfo = false;
                    portalLiberado = false;
                    reliquiaColetada = false;
                    naTelaBoss = false;
                    faseExtra = 0;
                    faseFinalizar();
                    jogadorResetar(&jogador, 200, 1000 - ALTURA_NOX);

                    gameover_destroy(&telaFim);
                    telaFimCarregada = false;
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


                if (noMenu && !naTelaSobre) {

                    int opcao = clicarMenu(evento.mouse.x, evento.mouse.y);
                    printf("Opcao clicada: %d\n", opcao);

                    if (opcao == 1) {
                        resetarPontuacao();
                        noMenu = false;
                        mostrandoObjetivos = (FASE_INICIAL == 1);
                        al_destroy_bitmap(imagemMenu);
                        imagemMenu = NULL;

                        nox = al_load_bitmap("nox.png");
                        if (!nox) {
                            printf("Erro ao carregar nox.png\n");
                            isRodando = false;
                            break;
                        }

                        if (FASE_INICIAL == 1) {
                            cenario = al_load_bitmap("cenario.jpeg");
                            reliquia = al_load_bitmap("reliquia.png");
                            if (!cenario || !reliquia) {
                                printf("Erro ao carregar imagens da fase 1\n");
                                isRodando = false;
                                break;
                            }
                            Plataforma base = plataformas[PLATAFORMA_RELIQUIA];
                            reliquiaOriginalLargura = al_get_bitmap_width(reliquia);
                            reliquiaOriginalAltura = al_get_bitmap_height(reliquia);
                            reliquiaAltura = reliquiaOriginalAltura * (reliquiaLargura / reliquiaOriginalLargura);
                            reliquiaX = base.x + (base.w - reliquiaLargura) / 2;
                            reliquiaY = base.y - reliquiaAltura;
                        }

                        if (FASE_INICIAL > 1) {
                            faseExtra = entrarFase(FASE_INICIAL, &jogador);
                            isRodando = faseExtra != 0;
                        }
                    }
                    else if (opcao == 2) {
                        naTelaSobre = true;
                    }
                    else if (opcao == 3) {
                        isRodando = false;
                    }

                }
                else if (naTelaSobre) {

                    // Botao VOLTAR AO MENU
                    if (evento.mouse.x >= 700 && evento.mouse.x <= 1220 &&
                        evento.mouse.y >= 820 && evento.mouse.y <= 970) {

                        naTelaSobre = false;
                    }

                }
                else if (mostrandoObjetivos) {
                    if (evento.mouse.button == 1 &&
                        clicarObjetivos(evento.mouse.x, evento.mouse.y)) {

                        mostrandoObjetivos = false;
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
                        adicionarPontos(faseExtra == 0 ? 500 : faseExtra == 2 ? 750 : 1000);
                        naTelaBoss = false;
                        finalizarCombate();

                        if (faseExtra == 0) {
                            /* terminou a fase 1: libera as imagens dela */
                            if (cenario) al_destroy_bitmap(cenario);
                            if (reliquia) al_destroy_bitmap(reliquia);
                            cenario = NULL;
                            reliquia = NULL;
                            faseExtra = entrarFase(2, &jogador);
                            isRodando = faseExtra != 0;
                        }
                        else if (faseExtra == 2) {
                            faseExtra = entrarFase(3, &jogador);
                            isRodando = faseExtra != 0;
                        }
                        else {
                            /* derrotou Zeus: fim de jogo com vitoria */
                            faseExtra = 0;
                            faseFinalizar();
                            naVitoria = true;
                        }
                    }
                    else if (perdeuCombate()) {
                        naTelaBoss = false;
                        naGameOver = true;
                        finalizarCombate();
                    }
                }
                else if (faseExtra != 0) {
                    faseClique(evento.mouse.x, evento.mouse.y);
                }
            }
            else if (evento.type == ALLEGRO_EVENT_TIMER) {
                if (naTelaBoss && perdeuCombate()) {
                    naTelaBoss = false;
                    naGameOver = true;
                    finalizarCombate();
                }
                if (!noMenu && !mostrandoInfo && !mostrandoObjetivos && !naTelaBoss && !naVitoria && !naGameOver) {
                    ALLEGRO_KEYBOARD_STATE teclado;
                    al_get_keyboard_state(&teclado);

                    bool esquerda = al_key_down(&teclado, ALLEGRO_KEY_LEFT);
                    bool direita = al_key_down(&teclado, ALLEGRO_KEY_RIGHT);
                    bool pular = al_key_down(&teclado, ALLEGRO_KEY_UP);

                    if (faseExtra != 0) {
                        ResultadoFase resultado = faseAtualizar(&jogador, esquerda, direita, pular);

                        if (resultado == FASE_MORREU) {
                            naGameOver = true;
                        }
                        else if (resultado == FASE_BOSS) {
                            faseFinalizar();

                            naTelaBoss = true;
                            iniciarCombate(faseExtra, NULL, nox);
                        }
                    }
                    else {
                        jogadorAtualizar(&jogador, esquerda, direita, pular,
                            plataformas, TOTAL_PLATAFORMAS);

                        if (reliquia && !reliquiaColetada) {
                            Plataforma areaReliquia = { reliquiaX, reliquiaY, reliquiaLargura, reliquiaAltura };
                            if (colide(jogador.x, jogador.y, LARGURA_NOX, ALTURA_NOX, areaReliquia)) {
                                reliquiaColetada = true;
                                al_destroy_bitmap(reliquia);
                                reliquia = NULL;
                                adicionarPontos(100);
                                mostrandoInfo = true;
                            }
                        }

                        if (portalLiberado && colide(jogador.x, jogador.y, LARGURA_NOX, ALTURA_NOX, portal)) {

                            if (cenario) {
                                al_destroy_bitmap(cenario);
                                cenario = NULL;
                            }

                            if (reliquia) {
                                al_destroy_bitmap(reliquia);
                                reliquia = NULL;
                            }

                            naTelaBoss = true;
                            iniciarCombate(1, NULL, nox);
                        }
                    }
                }
            }
        } while (isRodando && al_get_next_event(fila, &evento));

        if (!isRodando) break;

        if ((naGameOver || naVitoria) && !telaFimCarregada) {
            const char* imagem = naVitoria ? "vitoria.jpg" : "gameover.jpeg";

            faseFinalizar(); /* libera a fase antes de carregar a proxima tela */
            finalizarCombate();
            if (cenario) al_destroy_bitmap(cenario);
            if (reliquia) al_destroy_bitmap(reliquia);
            if (nox) al_destroy_bitmap(nox);
            cenario = NULL;
            reliquia = NULL;
            nox = NULL;
            telaFimCarregada = gameover_init(&telaFim, imagem, 1920, 1080);
            if (!telaFimCarregada) {
                printf("Erro ao carregar %s\n", imagem);
                break;
            }

            if (naVitoria) {
                /* posicao do botao VOLTE AO MENU na imagem de vitoria */
                telaFim.btn_x1 = 1920 * 0.311f;
                telaFim.btn_x2 = 1920 * 0.691f;
                telaFim.btn_y1 = 1080 * 0.853f;
                telaFim.btn_y2 = 1080 * 0.962f;
            }
        }


        if (!redesenhar) continue;

        if (naTelaSobre) {

            al_clear_to_color(al_map_rgb(5, 12, 35));

            // Painel principal
            al_draw_filled_rectangle(
                360, 190, 1560, 890,
                al_map_rgb(15, 30, 65)
            );

            // Borda do painel
            al_draw_rectangle(
                360, 190, 1560, 890,
                al_map_rgb(0, 200, 255), 5
            );

            // Titulo
            al_draw_text(
                fonteTitulo,
                al_map_rgb(0, 220, 255),
                960, 250,
                ALLEGRO_ALIGN_CENTER,
                "SOBRE O ERA QUEST"
            );

            al_draw_multiline_text(
                fonte,
                al_map_rgb(255, 255, 255),
                960, 370,
                1000, 55,
                ALLEGRO_ALIGN_CENTER,
                "Era Quest e um jogo de plataforma e aventura que combina exploracao,\n"
                "desafios e aprendizado em uma jornada por diferentes periodos da historia.\n"
                "Nele, acompanhamos Nox, um personagem que embarca em uma missao atraves\n"
                "de diferentes eras, enfrentando obstaculos, descobrindo curiosidades e\n"
                "superando desafios ao longo do caminho."
            );

            // Botao VOLTAR
            al_draw_filled_rectangle(
                700, 820, 1220, 970,
                al_map_rgb(10, 65, 120)
            );

            al_draw_rectangle(
                700, 820, 1220, 970,
                al_map_rgb(0, 220, 255), 5
            );

            al_draw_text(
                fonteTitulo,
                al_map_rgb(255, 255, 255),
                960, 865,
                ALLEGRO_ALIGN_CENTER,
                "VOLTAR"
            );

        }
        else if (noMenu) {

            desenharMenu(imagemMenu);

        }

        else if (naGameOver || naVitoria) {

            gameover_desenhar(&telaFim);

        }
        else if (naTelaBoss) {

            desenharCombate();
        }
        else if (faseExtra != 0) {

            faseDesenhar(&jogador, nox, fonte, fonteTitulo);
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
            if (mostrandoObjetivos) {
                desenharObjetivos(fonteTitulo, fonte);
            }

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

        if (!naTelaSobre && fonteScore) {
            al_draw_filled_rectangle(20, 15, 260, noMenu ? 50 : 80,
                al_map_rgba(0, 0, 0, 200));
            if (!noMenu) {
                al_draw_textf(fonteScore, al_map_rgb(255, 255, 255),
                    30, 20, 0, "SCORE: %06d", obterPontuacao());
            }
            al_draw_textf(fonteScore, al_map_rgb(255, 215, 0),
                30, noMenu ? 20 : 48, 0, "HI-SCORE: %06d", obterHiScore());
        }

        al_flip_display();
    }
    finalizarCombate();
    faseFinalizar();

    gameover_destroy(&telaFim);

    if (cenario) al_destroy_bitmap(cenario);
    if (nox) al_destroy_bitmap(nox);
    if (reliquia) al_destroy_bitmap(reliquia);
    if (fonte) al_destroy_font(fonte);
    if (fonteScore) al_destroy_font(fonteScore);
    if (fonteTitulo) al_destroy_font(fonteTitulo);
    if (imagemMenu) al_destroy_bitmap(imagemMenu);
    al_destroy_timer(timer);
    al_destroy_event_queue(fila);
    al_destroy_display(display);
    finalizarAudio();
    salvarHiScore();

    return 0;
}