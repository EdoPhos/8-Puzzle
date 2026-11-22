#include "SolucionadorAStar.h"

// Inicializa el puntero de registro de memoria en nulo
SolucionadorAStar::SolucionadorAStar() : listaAsignados(nullptr) {}

// Libera cualquier nodo dinámico al destruir el solucionador
SolucionadorAStar::~SolucionadorAStar() {
    liberarTodosLosNodos();
}

// Crea un nodo en memoria dinámica y lo enlaza al historial de asignación
NodoEstado* SolucionadorAStar::crearNodo(const Tablero& est, int g, int h, NodoEstado* padre) {
    NodoEstado* nuevo = new NodoEstado(est, g, h, padre);
    nuevo->siguienteAsignado = listaAsignados;
    listaAsignados = nuevo;
    return nuevo;
}

// Recorre la lista interna de nodos creados y libera su memoria con delete
void SolucionadorAStar::liberarTodosLosNodos() {
    while (listaAsignados != nullptr) {
        NodoEstado* temp = listaAsignados;
        listaAsignados = listaAsignados->siguienteAsignado;
        delete temp;
    }
}

// Sube por los punteros 'padre' hasta la raíz y encola los estados en orden cronológico
void SolucionadorAStar::reconstruirCamino(NodoEstado* nodoMeta, Cola<Tablero>& caminoSalida) {
    int longitud = 0;
    NodoEstado* actual = nodoMeta;
    while (actual != nullptr && actual->padre != nullptr) {
        longitud++;
        actual = actual->padre;
    }

    if (longitud == 0) return;

    Tablero* pasos = new Tablero[longitud];
    actual = nodoMeta;
    for (int i = longitud - 1; i >= 0; i--) {
        pasos[i] = actual->estado;
        actual = actual->padre;
    }

    for (int i = 0; i < longitud; i++) {
        caminoSalida.encolar(pasos[i]);
    }
    delete[] pasos;
}

// Ejecuta búsqueda A* completa usando MinHeap (abiertos) y TablaHash (cerrados)
bool SolucionadorAStar::resolverCompleto(const Tablero& inicial, const Tablero& meta, Cola<Tablero>& caminoSalida) {
    caminoSalida.limpiar();
    if (inicial == meta) return true;

    liberarTodosLosNodos();
    MinHeap<WrapperNodo> abiertos(256);
    TablaHashEstados cerrados;

    NodoEstado* raiz = crearNodo(inicial, 0, inicial.calcularManhattan(meta), nullptr);
    abiertos.insertar({ raiz });
    int nodosGenerados = 1;

    const int df[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };

    while (!abiertos.estaVacia()) {
        NodoEstado* actual = abiertos.extraerMin().nodo;
        std::string claveActual = actual->estado.serializar();

        if (cerrados.contiene(claveActual)) continue;
        cerrados.insertar(claveActual);

        if (actual->estado == meta) {
            reconstruirCamino(actual, caminoSalida);
            liberarTodosLosNodos();
            return true;
        }

        int fVacio, cVacio;
        actual->estado.enconVacio(fVacio, cVacio);

        for (int d = 0; d < 4; d++) {
            int nf = fVacio + df[d];
            int nc = cVacio + dc[d];
            if (nf >= 0 && nf < 3 && nc >= 0 && nc < 3) {
                Tablero sucesor = actual->estado;
                sucesor.moverFicha(nf, nc);

                if (!cerrados.contiene(sucesor.serializar())) {
                    if (nodosGenerados >= MAX_NODOS) {
                        liberarTodosLosNodos();
                        return false;
                    }
                    int nuevoG = actual->g + 1;
                    int nuevoH = sucesor.calcularManhattan(meta);
                    NodoEstado* hijo = crearNodo(sucesor, nuevoG, nuevoH, actual);
                    nodosGenerados++;
                    abiertos.insertar({ hijo });
                }
            }
        }
    }

    liberarTodosLosNodos();
    return false;
}

// Expande un árbol A* acotado a 'profundidadMax' y retorna el primer movimiento hacia el mejor nodo
Tablero SolucionadorAStar::sugerirSiguienteMovimiento(const Tablero& inicial, const Tablero& meta, int profundidadMax) {
    if (inicial == meta) return inicial;

    liberarTodosLosNodos();
    MinHeap<WrapperNodo> abiertos(128);
    TablaHashEstados cerrados;

    NodoEstado* raiz = crearNodo(inicial, 0, inicial.calcularManhattan(meta), nullptr);
    abiertos.insertar({ raiz });

    NodoEstado* mejorNodo = raiz;
    int nodosGenerados = 1;

    const int df[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };

    while (!abiertos.estaVacia()) {
        NodoEstado* actual = abiertos.extraerMin().nodo;
        std::string claveActual = actual->estado.serializar();

        if (cerrados.contiene(claveActual)) continue;
        cerrados.insertar(claveActual);

        if (actual->g > 0) {
            if (mejorNodo == raiz || actual->h < mejorNodo->h ||
                (actual->h == mejorNodo->h && actual->f < mejorNodo->f)) {
                mejorNodo = actual;
            }
        }

        if (actual->estado == meta) {
            mejorNodo = actual;
            break;
        }

        if (actual->g >= profundidadMax) continue;

        int fVacio, cVacio;
        actual->estado.enconVacio(fVacio, cVacio);

        for (int d = 0; d < 4; d++) {
            int nf = fVacio + df[d];
            int nc = cVacio + dc[d];
            if (nf >= 0 && nf < 3 && nc >= 0 && nc < 3) {
                Tablero sucesor = actual->estado;
                sucesor.moverFicha(nf, nc);

                if (!cerrados.contiene(sucesor.serializar()) && nodosGenerados < MAX_NODOS) {
                    int nuevoG = actual->g + 1;
                    int nuevoH = sucesor.calcularManhattan(meta);
                    NodoEstado* hijo = crearNodo(sucesor, nuevoG, nuevoH, actual);
                    nodosGenerados++;
                    abiertos.insertar({ hijo });
                }
            }
        }
    }

    NodoEstado* cursor = mejorNodo;
    while (cursor != nullptr && cursor->padre != nullptr && cursor->padre != raiz) {
        cursor = cursor->padre;
    }

    Tablero sugerencia = (cursor != nullptr) ? cursor->estado : inicial;
    liberarTodosLosNodos();
    return sugerencia;
}