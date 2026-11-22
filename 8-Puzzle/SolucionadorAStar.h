#ifndef SOLUCIONADOR_ASTAR_H
#define SOLUCIONADOR_ASTAR_H

#include "Tablero.h"
#include "Estructuras.h"

/**
  Nodo del árbol de búsqueda A* que almacena un estado del tablero y sus costos.
 */
struct NodoEstado {
    Tablero estado;
    int g; // Costo real acumulado desde la raíz (profundidad)
    int h; // Heurística: Distancia Manhattan hacia la meta
    int f; // Costo total estimado: f(n) = g(n) + h(n)
    NodoEstado* padre;
    NodoEstado* siguienteAsignado; // Enlace interno para liberar toda la memoria dinámica

    // Constructor que inicializa el estado, costos y puntero al nodo padre
    NodoEstado(const Tablero& est, int costoG, int costoH, NodoEstado* p = nullptr)
        : estado(est), g(costoG), h(costoH), f(costoG + costoH), padre(p), siguienteAsignado(nullptr) {
    }
};

/**
 Envoltorio de puntero para ordenar nodos por menor f(n) dentro del MinHeap.
 */
struct WrapperNodo {
    NodoEstado* nodo;

    // Sobrecarga del operador < para dar prioridad al menor f(n) y desempatar por menor h(n)
    bool operator<(const WrapperNodo& otro) const {
        if (nodo->f != otro.nodo->f) return nodo->f < otro.nodo->f;
        return nodo->h < otro.nodo->h;
    }
};

/**
 Clase que implementa el algoritmo de búsqueda informada A* con Distancia Manhattan.
 */
class SolucionadorAStar {
private:
    NodoEstado* listaAsignados;
    static const int MAX_NODOS = 120000;

    // Reserva memoria para un nuevo nodo y lo registra en la lista de limpieza
    NodoEstado* crearNodo(const Tablero& est, int g, int h, NodoEstado* padre);

    // Libera todos los nodos dinámicos creados durante una búsqueda
    void liberarTodosLosNodos();

    // Reconstruye la secuencia de movimientos desde la raíz hasta el nodo meta en una Cola
    void reconstruirCamino(NodoEstado* nodoMeta, Cola<Tablero>& caminoSalida);

public:
    // Constructor por defecto
    SolucionadorAStar();

    // Destructor: asegura la liberación de memoria residual
    ~SolucionadorAStar();

    // Calcula la trayectoria óptima completa desde 'inicial' hasta 'meta' para el Modo Inteligente
    bool resolverCompleto(const Tablero& inicial, const Tablero& meta, Cola<Tablero>& caminoSalida);

    // Genera un árbol de profundidad controlada y devuelve el mejor movimiento inmediato para el Modo Manual
    Tablero sugerirSiguienteMovimiento(const Tablero& inicial, const Tablero& meta, int profundidadMax = 8);
};

#endif