#include "ModosJuego.h"
#include <cstdio>

// Inicializa el mensaje de estado por defecto
ModoJuego::ModoJuego() : mensajeEstado("Listo para jugar.") {}

// Verifica colisión punto-rectángulo para clics del ratón
bool ModoJuego::clicEnRect(float mx, float my, float x, float y, float w, float h) const {
    return (mx >= x && mx <= x + w && my >= y && my <= y + h);
}

// Dibuja un botón rectangular con texto centrado
bool ModoJuego::dibujarBoton(float x, float y, float w, float h, const char* texto, ALLEGRO_FONT* fuente, ALLEGRO_COLOR colorFondo) const {
    al_draw_filled_rounded_rectangle(x, y, x + w, y + h, 8, 8, colorFondo);
    al_draw_rounded_rectangle(x, y, x + w, y + h, 8, 8, al_map_rgb(255, 255, 255), 2.0f);
    al_draw_text(fuente, al_map_rgb(255, 255, 255), x + w / 2.0f, y + (h - 20) / 2.0f, ALLEGRO_ALIGN_CENTER, texto);
    return true;
}

// Renderiza la cuadrícula 3x3 resaltando en verde la ficha sugerida por A* cuando aplica
void ModoJuego::dibujarTablero(const Tablero& tab, float x0, float y0, float tamCelda, ALLEGRO_FONT* fuente, const char* titulo, bool resaltarSugerencia, const Tablero* tabSugerido) const {
    al_draw_text(fuente, al_map_rgb(230, 230, 230), x0 + (tamCelda * 3) / 2.0f, y0 - 32, ALLEGRO_ALIGN_CENTER, titulo);
    al_draw_filled_rounded_rectangle(x0 - 6, y0 - 6, x0 + tamCelda * 3 + 6, y0 + tamCelda * 3 + 6, 10, 10, al_map_rgb(40, 44, 52));

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            float cx = x0 + j * tamCelda;
            float cy = y0 + i * tamCelda;
            int val = tab.ObtVal(i,j);

            if (val == 0) {
                al_draw_filled_rounded_rectangle(cx + 4, cy + 4, cx + tamCelda - 4, cy + tamCelda - 4, 6, 6, al_map_rgb(25, 28, 34));
            }else {
                // Color base de las fichas
                ALLEGRO_COLOR colorFicha = al_map_rgb(108, 92, 231);
                // Mantiene el verde para la sugerencia A*
                if (resaltarSugerencia && tabSugerido != nullptr && tabSugerido->ObtVal(i, j) == 0) {
                    colorFicha = al_map_rgb(39, 174, 96);
                }
                al_draw_filled_rounded_rectangle(cx + 4, cy + 4, cx + tamCelda - 4, cy + tamCelda - 4, 8, 8, colorFicha);
                al_draw_rounded_rectangle(cx + 4, cy + 4, cx + tamCelda - 4, cy + tamCelda - 4, 8, 8, al_map_rgb(255, 255, 255), 1.5f);

                char numStr[4];
                snprintf(numStr, sizeof(numStr), "%d", val);
                al_draw_text(fuente, al_map_rgb(255, 255, 255), cx + tamCelda / 2.0f, cy + (tamCelda - 24) / 2.0f, ALLEGRO_ALIGN_CENTER, numStr);
            }
        }
    }
}

// MODO MANUAL

// Inicializa contadores y selecciona por defecto el Nivel 1 (Clásico)
ModoManual::ModoManual() : movimientos(0), completado(false), mostrandoSugerencia(false), nivelDificultad(1) {}

// Configura la meta y mezcla el tablero según el nivel activo (1: Clásico, 2: Espiral)
void ModoManual::iniciar() {
    if (nivelDificultad == 1) {
        tableroMeta.configMetaClasi();
        tableroActual.generarAleatorio(tableroMeta, 20);
        mensajeEstado = "Nivel 1 (Clasico): Ordena del 1 al 8 por filas.";
    }
    else {
        tableroMeta.configMetaEsp();
        tableroActual.generarAleatorio(tableroMeta, 45);
        mensajeEstado = "Nivel 2 (Espiral): Ordena en caracol con hueco al centro.";
    }
    movimientos = 0;
    completado = false;
    mostrandoSugerencia = false;
}

// Método de actualización por fotograma
void ModoManual::actualizar(double dt) {
    (void)dt;
}

// Atiende clics en los botones laterales y desplazamientos de fichas en el tablero
void ModoManual::procesarClic(float mx, float my, GestorPuntuaciones& gestor, const std::string& aliasJugador) {
    if (clicEnRect(mx, my, 510, 130, 260, 44)) {
        iniciar();
        return;
    }
    if (clicEnRect(mx, my, 510, 188, 260, 44)) {
        nivelDificultad = (nivelDificultad == 1) ? 2 : 1;
        iniciar();
        return;
    }
    if (clicEnRect(mx, my, 510, 246, 260, 44) && !completado) {
        tableroSugerido = solver.sugerirSiguienteMovimiento(tableroActual, tableroMeta, 8);
        mostrandoSugerencia = true;
        mensajeEstado = "Sugerencia A* calculada (ficha resaltada en naranja).";
        return;
    }

    if (completado) return;

    float x0 = 100.0f, y0 = 140.0f, tam = 115.0f;
    if (mx >= x0 && mx < x0 + tam * 3 && my >= y0 && my < y0 + tam * 3) {
        int col = static_cast<int>((mx - x0) / tam);
        int fila = static_cast<int>((my - y0) / tam);

        if (tableroActual.moverFicha(fila, col)) {
            movimientos++;
            mostrandoSugerencia = false;
            if (tableroActual == tableroMeta) {
                completado = true;
                int base = (nivelDificultad == 1) ? 500 : 1000;
                int puntos = base - (movimientos * 5);
                if (puntos < 100) puntos = 100;
                gestor.registrarPuntos(aliasJugador, puntos);

                char buf[100];
                snprintf(buf, sizeof(buf), "Completado en %d movs! +%d pts acumulados a %s.", movimientos, puntos, aliasJugador.c_str());
                mensajeEstado = buf;
            }
            else {
                mensajeEstado = "Movimiento valido realizado.";
            }
        }
        else {
            mensajeEstado = "Movimiento invalido: elige una ficha junto al hueco.";
        }
    }
}

// Renderiza la interfaz gráfica completa del Modo Manual
void ModoManual::dibujar(ALLEGRO_FONT* fuenteGrande, ALLEGRO_FONT* fuenteNormal) const {
    al_draw_text(fuenteGrande, al_map_rgb(241, 196, 15), 450, 30, ALLEGRO_ALIGN_CENTER, "MODO MANUAL - 8 PUZZLE");

    dibujarTablero(tableroActual, 100, 140, 115, fuenteGrande, "TABLERO ACTUAL", mostrandoSugerencia, &tableroSugerido);

    char infoMovs[80];
    snprintf(infoMovs, sizeof(infoMovs), "Movimientos: %d  |  Heuristica Manhattan h(n): %d", movimientos, tableroActual.calcularManhattan(tableroMeta));
    al_draw_text(fuenteNormal, al_map_rgb(200, 200, 200), 100, 510, 0, infoMovs);
    al_draw_text(fuenteNormal, al_map_rgb(46, 204, 113), 100, 540, 0, mensajeEstado.c_str());

    dibujarBoton(510, 130, 260, 44, "Nuevo Juego Aleatorio", fuenteNormal, al_map_rgb(41, 128, 185));
    const char* txtNivel = (nivelDificultad == 1) ? "Nivel 1: Clasico (Filas)" : "Nivel 2: Espiral (Caracol)";
    dibujarBoton(510, 188, 260, 44, txtNivel, fuenteNormal, al_map_rgb(142, 68, 173));
    dibujarBoton(510, 246, 260, 44, "Sugerir Jugada (A*)", fuenteNormal, al_map_rgb(39, 174, 96));

    dibujarTablero(tableroMeta, 572, 355, 45, fuenteNormal, "OBJETIVO DEL NIVEL");
}

// MODO INTELIGENTE 

// Inicializa el estado de animación y variables de captura manual
ModoInteligente::ModoInteligente()
    : ejecutandoAuto(false), temporizadorPaso(0.0), pasoActual(0), totalPasos(0), modoEdicion(0), indiceEdicion(0) {
    for (int i = 0; i < 9; i++) usados[i] = false;
}

// Configura un escenario inicial aleatorio y la meta clásica por defecto
void ModoInteligente::iniciar() {
    tableroMeta.configMetaClasi();
    tableroActual.generarAleatorio(tableroMeta, 25);
    pasosSolucion.limpiar();
    ejecutandoAuto = false;
    pasoActual = 0;
    totalPasos = 0;
    modoEdicion = 0;
    mensajeEstado = "Configura Inicio/Meta o presiona Resolver Paso a Paso.";
}

// Activa el modo de captura de 9 dígitos únicos (0..8) para el tablero seleccionado
void ModoInteligente::iniciarEdicion(int tipo) {
    ejecutandoAuto = false;
    pasosSolucion.limpiar();
    modoEdicion = tipo;
    indiceEdicion = 0;
    for (int i = 0; i < 9; i++) usados[i] = false;

    Tablero& objetivo = (tipo == 1) ? tableroActual : tableroMeta;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            objetivo.establecerVal(i, j, 0);

    mensajeEstado = (tipo == 1) ? "Teclea 9 digitos (0-8) para el tablero INICIAL..."
        : "Teclea 9 digitos (0-8) para el tablero META...";
}

// Registra cada dígito presionado evitando números repetidos
void ModoInteligente::procesarTecla(int keycode) {
    if (modoEdicion == 0) return;

    int digito = -1;
    if (keycode >= ALLEGRO_KEY_0 && keycode <= ALLEGRO_KEY_8) {
        digito = keycode - ALLEGRO_KEY_0;
    }
    else if (keycode >= ALLEGRO_KEY_PAD_0 && keycode <= ALLEGRO_KEY_PAD_8) {
        digito = keycode - ALLEGRO_KEY_PAD_0;
    }

    if (digito >= 0 && digito <= 8 && !usados[digito]) {
        usados[digito] = true;
        int fila = indiceEdicion / 3;
        int col = indiceEdicion % 3;
        if (modoEdicion == 1) tableroActual.establecerVal(fila, col, digito);
        else tableroMeta.establecerVal(fila, col, digito);

        indiceEdicion++;
        if (indiceEdicion == 9) {
            modoEdicion = 0;
            mensajeEstado = "Tablero personalizado configurado correctamente.";
        }
    }
}

// Desencola y muestra cada estado de la ruta óptima cada 0.45 segundos
void ModoInteligente::actualizar(double dt) {
    if (ejecutandoAuto && !pasosSolucion.estaVacia()) {
        temporizadorPaso += dt;
        if (temporizadorPaso >= 0.45) {
            temporizadorPaso = 0.0;
            tableroActual = pasosSolucion.obtenerFrente();
            pasosSolucion.desencolar();
            pasoActual++;

            char buf[80];
            snprintf(buf, sizeof(buf), "Ejecutando traza A*: Paso %d de %d", pasoActual, totalPasos);
            mensajeEstado = buf;

            if (pasosSolucion.estaVacia()) {
                ejecutandoAuto = false;
                mensajeEstado = "Meta alcanzada mediante algoritmo A*!";
            }
        }
    }
}

// Gestiona las acciones de edición, validación de solubilidad y ejecución de A*
void ModoInteligente::procesarClic(float mx, float my, GestorPuntuaciones& gestor, const std::string& aliasJugador) {
    (void)gestor;
    (void)aliasJugador;

    if (clicEnRect(mx, my, 620, 130, 230, 42)) {
        ejecutandoAuto = false;
        modoEdicion = 0;
        pasosSolucion.limpiar();
        tableroActual.generarAleatorio(tableroMeta, 25);
        mensajeEstado = "Tablero inicial aleatorio generado.";
        return;
    }
    if (clicEnRect(mx, my, 620, 182, 230, 42)) {
        iniciarEdicion(1);
        return;
    }
    if (clicEnRect(mx, my, 620, 234, 230, 42)) {
        iniciarEdicion(2);
        return;
    }
    if (clicEnRect(mx, my, 620, 295, 230, 48)) {
        modoEdicion = 0;
        if (tableroActual == tableroMeta) {
            mensajeEstado = "El tablero ya esta en el estado meta.";
            return;
        }
        if (!tableroActual.esResoluble(tableroMeta)) {
            mensajeEstado = "ERROR: No existe traza de solucion (paridad incompatible).";
            return;
        }
        mensajeEstado = "Calculando ruta optima con A*...";
        if (solver.resolverCompleto(tableroActual, tableroMeta, pasosSolucion)) {
            totalPasos = pasosSolucion.tamano();
            pasoActual = 0;
            temporizadorPaso = 0.0;
            ejecutandoAuto = true;
        }
        else {
            mensajeEstado = "No se encontro solucion dentro del limite de nodos.";
        }
        return;
    }
}

// Dibuja los tableros Inicial y Meta junto con la distancia Manhattan y los controles
void ModoInteligente::dibujar(ALLEGRO_FONT* fuenteGrande, ALLEGRO_FONT* fuenteNormal) const {
    al_draw_text(fuenteGrande, al_map_rgb(46, 204, 113), 450, 30, ALLEGRO_ALIGN_CENTER, "MODO INTELIGENTE - BUSQUEDA A*");

    dibujarTablero(tableroActual, 60, 140, 85, fuenteGrande, "ESTADO ACTUAL / INICIO");
    dibujarTablero(tableroMeta, 340, 140, 85, fuenteGrande, "ESTADO META");

    char info[90];
    snprintf(info, sizeof(info), "Distancia Manhattan h(n): %d   |   Pasos en cola: %d", tableroActual.calcularManhattan(tableroMeta), pasosSolucion.tamano());
    al_draw_text(fuenteNormal, al_map_rgb(200, 200, 200), 60, 430, 0, info);
    al_draw_text(fuenteNormal, al_map_rgb(241, 196, 15), 60, 465, 0, mensajeEstado.c_str());

    dibujarBoton(620, 130, 230, 42, "Inicio Aleatorio", fuenteNormal, al_map_rgb(41, 128, 185));
    dibujarBoton(620, 182, 230, 42, "Editar Inicio (Teclado)", fuenteNormal, al_map_rgb(142, 68, 173));
    dibujarBoton(620, 234, 230, 42, "Editar Meta (Teclado)", fuenteNormal, al_map_rgb(142, 68, 173));
    dibujarBoton(620, 295, 230, 48, "Resolver Paso a Paso", fuenteNormal, al_map_rgb(39, 174, 96));
}