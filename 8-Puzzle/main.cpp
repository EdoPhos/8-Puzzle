#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <cstdlib>
#include <ctime>
#include <cstdio>
#include <string>
#include "ModosJuego.h"
#include "GestorPuntuaciones.h"

enum EstadoPantalla {MENU_PRINCIPAL,JUGANDO_MANUAL,JUGANDO_INTELIGENTE,REPORTE_PUNTUACIONES};

// Función principal: inicializa Allegro 5, gestiona eventos y coordina el polimorfismo de modos
int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    if (!al_init()) return -1;
    al_install_mouse();
    al_install_keyboard();
    al_init_primitives_addon();
    al_init_font_addon();
    al_init_ttf_addon();

    ALLEGRO_DISPLAY* ventana = al_create_display(900, 620);
    if (!ventana) return -1;
    al_set_window_title(ventana, "8-Puzzle");

    ALLEGRO_FONT* fuenteGrande = al_load_ttf_font("arial.ttf", 26, 0);
    ALLEGRO_FONT* fuenteNormal = al_load_ttf_font("arial.ttf", 18, 0);
    if (!fuenteGrande) fuenteGrande = al_create_builtin_font();
    if (!fuenteNormal) fuenteNormal = al_create_builtin_font();

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / 60.0);
    ALLEGRO_EVENT_QUEUE* colaEventos = al_create_event_queue();

    al_register_event_source(colaEventos, al_get_display_event_source(ventana));
    al_register_event_source(colaEventos, al_get_timer_event_source(timer));
    al_register_event_source(colaEventos, al_get_mouse_event_source());
    al_register_event_source(colaEventos, al_get_keyboard_event_source());

    GestorPuntuaciones gestor("puntuaciones.txt");
    ModoManual modoManual;
    ModoInteligente modoInteligente;

    ModoJuego* modoActivo = nullptr;
    EstadoPantalla pantalla = MENU_PRINCIPAL;
    std::string aliasJugador = "Jugador1";
    bool editandoAlias = false;
    bool ejecutando = true;
    bool redibujar = true;

    al_start_timer(timer);

    while (ejecutando) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(colaEventos, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            ejecutando = false;
        }
        else if (ev.type == ALLEGRO_EVENT_TIMER) {
            if (modoActivo != nullptr) {
                modoActivo->actualizar(1.0 / 60.0);
            }
            redibujar = true;
        }
        else if (ev.type == ALLEGRO_EVENT_KEY_CHAR && pantalla == MENU_PRINCIPAL && editandoAlias) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_BACKSPACE && !aliasJugador.empty()) {
                aliasJugador.pop_back();
            }
            else if (ev.keyboard.keycode == ALLEGRO_KEY_ENTER) {
                editandoAlias = false;
            }
            else if (ev.keyboard.unichar >= 33 && ev.keyboard.unichar <= 126 && aliasJugador.size() < 15) {
                aliasJugador += static_cast<char>(ev.keyboard.unichar);
            }
        }
        else if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (modoActivo != nullptr) {
                modoActivo->procesarTecla(ev.keyboard.keycode);
            }
        }
        else if (ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN && ev.mouse.button == 1) {
            float mx = static_cast<float>(ev.mouse.x);
            float my = static_cast<float>(ev.mouse.y);

            if (pantalla == MENU_PRINCIPAL) {
                editandoAlias = (mx >= 300 && mx <= 600 && my >= 165 && my <= 205);

                if (mx >= 300 && mx <= 600 && my >= 235 && my <= 285) {
                    modoActivo = &modoManual;
                    modoActivo->iniciar();
                    pantalla = JUGANDO_MANUAL;
                }
                else if (mx >= 300 && mx <= 600 && my >= 305 && my <= 355) {
                    modoActivo = &modoInteligente;
                    modoActivo->iniciar();
                    pantalla = JUGANDO_INTELIGENTE;
                }
                else if (mx >= 300 && mx <= 600 && my >= 375 && my <= 425) {
                    gestor.cargarDesdeArchivo();
                    pantalla = REPORTE_PUNTUACIONES;
                }
                else if (mx >= 300 && mx <= 600 && my >= 445 && my <= 495) {
                    ejecutando = false;
                }
            }
            else {
                if (mx >= 20 && mx <= 140 && my >= 20 && my <= 58) {
                    modoActivo = nullptr;
                    pantalla = MENU_PRINCIPAL;
                }
                else if (modoActivo != nullptr) {
                    modoActivo->procesarClic(mx, my, gestor, aliasJugador);
                }
            }
        }

        if (redibujar && al_is_event_queue_empty(colaEventos)) {
            redibujar = false;
            al_clear_to_color(al_map_rgb(24, 26, 31));

            if (pantalla == MENU_PRINCIPAL) {
                al_draw_text(fuenteGrande, al_map_rgb(52, 152, 219), 450, 50, ALLEGRO_ALIGN_CENTER, "8-PUZZLE");
                al_draw_text(fuenteNormal, al_map_rgb(180, 180, 180), 450, 90, ALLEGRO_ALIGN_CENTER, "Estructuras de Datos II/Programacion II");

                al_draw_text(fuenteNormal, al_map_rgb(255, 255, 255), 450, 138, ALLEGRO_ALIGN_CENTER, "Alias del Jugador (Clic para editar):");
                ALLEGRO_COLOR bordeAlias = editandoAlias ? al_map_rgb(46, 204, 113) : al_map_rgb(150, 150, 150);
                al_draw_filled_rounded_rectangle(300, 165, 600, 205, 6, 6, al_map_rgb(40, 44, 52));
                al_draw_rounded_rectangle(300, 165, 600, 205, 6, 6, bordeAlias, 2.0f);
                al_draw_text(fuenteNormal, al_map_rgb(255, 255, 255), 450, 175, ALLEGRO_ALIGN_CENTER, aliasJugador.c_str());

                auto dibujarBtnMenu = [&](float y, const char* txt, ALLEGRO_COLOR col) {
                    al_draw_filled_rounded_rectangle(300, y, 600, y + 50, 8, 8, col);
                    al_draw_rounded_rectangle(300, y, 600, y + 50, 8, 8, al_map_rgb(255, 255, 255), 2.0f);
                    al_draw_text(fuenteNormal, al_map_rgb(255, 255, 255), 450, y + 15, ALLEGRO_ALIGN_CENTER, txt);
                    };

                dibujarBtnMenu(235, "1. Modo Manual", al_map_rgb(41, 128, 185));
                dibujarBtnMenu(305, "2. Modo Inteligente ", al_map_rgb(39, 174, 96));
                dibujarBtnMenu(375, "3. Tabla de Puntuaciones", al_map_rgb(142, 68, 173));
                dibujarBtnMenu(445, "4. Salir", al_map_rgb(192, 57, 43));
            }
            else {
                al_draw_filled_rounded_rectangle(20, 20, 140, 58, 6, 6, al_map_rgb(192, 57, 43));
                al_draw_text(fuenteNormal, al_map_rgb(255, 255, 255), 80, 30, ALLEGRO_ALIGN_CENTER, "< Menu");

                if (pantalla == REPORTE_PUNTUACIONES) {
                    al_draw_text(fuenteGrande, al_map_rgb(241, 196, 15), 450, 40, ALLEGRO_ALIGN_CENTER, "REPORTE DE PUNTUACIONES");
                    al_draw_text(fuenteNormal, al_map_rgb(52, 152, 219), 200, 110, 0, "POSICION   ALIAS                    PUNTOS       FECHA");
                    al_draw_line(180, 140, 740, 140, al_map_rgb(100, 100, 100), 2.0f);

                    int total = gestor.obtenerCantidad();
                    int limiteMostrar = (total > 10) ? 10 : total;
                    for (int i = 0; i < limiteMostrar; i++) {
                        const RegistroJugador& reg = gestor.obtenerRegistro(i);
                        char linea[120];
                        snprintf(linea, sizeof(linea), "#%-9d %-24s %-12d %s", i + 1, reg.alias.c_str(), reg.puntuacion, reg.fecha.c_str());
                        al_draw_text(fuenteNormal, al_map_rgb(240, 240, 240), 200, 155 + i * 35, 0, linea);
                    }
                    if (total == 0) {
                        al_draw_text(fuenteNormal, al_map_rgb(180, 180, 180), 450, 200, ALLEGRO_ALIGN_CENTER, "Aun no hay puntuaciones registradas.");
                    }
                }
                else if (modoActivo != nullptr) {
                    modoActivo->dibujar(fuenteGrande, fuenteNormal);
                }
            }

            al_flip_display();
        }
    }

    al_destroy_font(fuenteGrande);
    al_destroy_font(fuenteNormal);
    al_destroy_timer(timer);
    al_destroy_event_queue(colaEventos);
    al_destroy_display(ventana);
    return 0;
}