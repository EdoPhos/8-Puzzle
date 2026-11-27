#ifndef MODOS_JUEGO_H
#define MODOS_JUEGO_H

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>
#include <string>
#include "Tablero.h"
#include "SolucionadorAStar.h"
#include "GestorPuntuaciones.h"

/**
 Clase Base Abstracta que define la interfaz polimórfica de los modos de juego.
 */
class ModoJuego {
protected:
    Tablero tableroActual;
    Tablero tableroMeta;
    SolucionadorAStar solver;
    std::string mensajeEstado;

    // Dibuja gráficamente cualquier tablero 3x3 en las coordenadas y escala indicadas
    void dibujarTablero(const Tablero& tab, float x0, float y0, float tamCelda, ALLEGRO_FONT* fuente, const char* titulo, bool resaltarSugerencia = false, const Tablero* tabSugerido = nullptr) const;

    // Renderiza un botón interactivo con bordes redondeados y texto centrado
    bool dibujarBoton(float x, float y, float w, float h, const char* texto, ALLEGRO_FONT* fuente, ALLEGRO_COLOR colorFondo) const;

    // Evalúa si las coordenadas del ratón (mx, my) caen dentro de un rectángulo dado
    bool clicEnRect(float mx, float my, float x, float y, float w, float h) const;

public:
    // Constructor por defecto
    ModoJuego();

    // Destructor virtual para garantizar liberación polimórfica correcta
    virtual ~ModoJuego() {}

    // Métodos virtuales puros implementados por cada modo de juego (Polimorfismo)
    virtual void iniciar() = 0;
    virtual void actualizar(double dt) = 0;
    virtual void procesarClic(float mx, float my, GestorPuntuaciones& gestor, const std::string& aliasJugador) = 0;
    virtual void procesarTecla(int keycode) = 0;
    virtual void dibujar(ALLEGRO_FONT* fuenteGrande, ALLEGRO_FONT* fuenteNormal) const = 0;
};

/**
 Clase derivada que implementa el Modo Manual con 2 niveles y sugerencia A*.
 */
class ModoManual : public ModoJuego {
private:
    int movimientos;
    bool completado;
    bool mostrandoSugerencia;
    Tablero tableroSugerido;
    int nivelDificultad; // 1 = Clásico (1-8 lineal), 2 = Espiral (1-8 caracol)

public:
    // Constructor del Modo Manual
    ModoManual();

    // Inicializa el tablero según el nivel seleccionado (Clásico o Espiral)
    void iniciar() override;

    // Actualiza la lógica temporal del modo manual
    void actualizar(double dt) override;

    // Gestiona los clics sobre las fichas y los botones de control/sugerencia
    void procesarClic(float mx, float my, GestorPuntuaciones& gestor, const std::string& aliasJugador) override;

    // Procesa entradas de teclado (sin uso en modo manual)
    void procesarTecla(int keycode) override {}

    // Dibuja el tablero, estadísticas, botones y objetivo del nivel actual
    void dibujar(ALLEGRO_FONT* fuenteGrande, ALLEGRO_FONT* fuenteNormal) const override;
};

/**
 Clase derivada que implementa el Modo Inteligente con búsqueda óptima A*.
 */
class ModoInteligente : public ModoJuego {
private:
    Cola<Tablero> pasosSolucion;
    bool ejecutandoAuto;
    double temporizadorPaso;
    int pasoActual;
    int totalPasos;

    int modoEdicion; // 0 = Ninguno, 1 = Editando Inicio, 2 = Editando Meta
    int indiceEdicion;
    bool usados[9];

    // Prepara la captura secuencial por teclado de los 9 dígitos de un tablero
    void iniciarEdicion(int tipo);

public:
    // Constructor del Modo Inteligente
    ModoInteligente();

    // Reinicia los tableros y limpia la cola de pasos de solución
    void iniciar() override;

    // Controla la animación automática paso a paso cuando A* encuentra solución
    void actualizar(double dt) override;

    // Gestiona botones de configuración aleatoria/manual y ejecución de A*
    void procesarClic(float mx, float my, GestorPuntuaciones& gestor, const std::string& aliasJugador) override;

    // Captura los dígitos del 0 al 8 para personalizar tablero inicial o meta
    void procesarTecla(int keycode) override;

    // Dibuja ambos tableros (Actual y Meta), heurística Manhattan y controles
    void dibujar(ALLEGRO_FONT* fuenteGrande, ALLEGRO_FONT* fuenteNormal) const override;
};

#endif