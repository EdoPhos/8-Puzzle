#ifndef ESTRUCTURAS_H
#define ESTRUCTURAS_H

#include <string>
#include <stdexcept>
#include <cstddef>

/**
 * @brief Cola dinámica genérica (FIFO) implementada sin STL con Regla de Tres.
 */
template <typename T>
class Cola {
private:
    struct NodoCola {
        T dato;
        NodoCola* siguiente;
        NodoCola(const T& d) : dato(d), siguiente(nullptr) {}
    };

    NodoCola* frente;
    NodoCola* final;
    int count;

public:
    // Constructor por defecto
    Cola() : frente(nullptr), final(nullptr), count(0) {}

    // Constructor de copia (Regla de Tres)
    Cola(const Cola& otra) : frente(nullptr), final(nullptr), count(0) {
        NodoCola* actual = otra.frente;
        while (actual != nullptr) {
            encolar(actual->dato);
            actual = actual->siguiente;
        }
    }

    // Operador de asignación (Regla de Tres)
    Cola& operator=(const Cola& otra) {
        if (this != &otra) {
            limpiar();
            NodoCola* actual = otra.frente;
            while (actual != nullptr) {
                encolar(actual->dato);
                actual = actual->siguiente;
            }
        }
        return *this;
    }

    // Destructor (Regla de Tres)
    ~Cola() { limpiar(); }

    // Inserta un elemento al final de la cola
    void encolar(const T& dato) {
        NodoCola* nuevo = new NodoCola(dato);
        if (estaVacia()) {
            frente = final = nuevo;
        }
        else {
            final->siguiente = nuevo;
            final = nuevo;
        }
        count++;
    }

    // Elimina el elemento situado al frente de la cola
    void desencolar() {
        if (estaVacia()) return;
        NodoCola* temp = frente;
        frente = frente->siguiente;
        if (frente == nullptr) final = nullptr;
        delete temp;
        count--;
    }

    // Devuelve una referencia constante al primer elemento de la cola
    const T& obtenerFrente() const {
        if (estaVacia()) throw std::underflow_error("La cola esta vacia.");
        return frente->dato;
    }

    // Indica si la cola no contiene elementos
    bool estaVacia() const { return count == 0; }

    // Devuelve la cantidad actual de elementos en la cola
    int tamano() const { return count; }

    // Libera todos los nodos de la cola
    void limpiar() {
        while (!estaVacia()) desencolar();
    }
};

/**
 * @brief Montículo binario de mínimos (Cola de Prioridad) implementado sin STL.
 */
template <typename T>
class MinHeap {
private:
    T* datos;
    int capacidad;
    int count;

    // Duplica la capacidad del arreglo dinámico cuando se llena
    void redimensionar() {
        int nuevaCap = capacidad * 2;
        T* nuevo = new T[nuevaCap];
        for (int i = 0; i < count; i++) nuevo[i] = datos[i];
        delete[] datos;
        datos = nuevo;
        capacidad = nuevaCap;
    }

    // Sube un elemento hasta restaurar la propiedad de Min-Heap en O(log n)
    void flotar(int idx) {
        while (idx > 0) {
            int padre = (idx - 1) / 2;
            if (datos[idx] < datos[padre]) {
                T temp = datos[idx];
                datos[idx] = datos[padre];
                datos[padre] = temp;
                idx = padre;
            }
            else {
                break;
            }
        }
    }

    // Baja un elemento hasta restaurar la propiedad de Min-Heap en O(log n)
    void hundir(int idx) {
        while (true) {
            int menor = idx;
            int izq = 2 * idx + 1;
            int der = 2 * idx + 2;

            if (izq < count && datos[izq] < datos[menor]) menor = izq;
            if (der < count && datos[der] < datos[menor]) menor = der;

            if (menor != idx) {
                T temp = datos[idx];
                datos[idx] = datos[menor];
                datos[menor] = temp;
                idx = menor;
            }
            else {
                break;
            }
        }
    }

public:
    // Constructor: reserva memoria dinámica inicial
    MinHeap(int capInicial = 64) : capacidad(capInicial), count(0) {
        datos = new T[capacidad];
    }

    // Destructor: libera el arreglo dinámico
    ~MinHeap() { delete[] datos; }

    // Inserta un elemento y lo acomoda hacia arriba
    void insertar(const T& val) {
        if (count == capacidad) redimensionar();
        datos[count] = val;
        flotar(count);
        count++;
    }

    // Extrae y devuelve el elemento mínimo (raíz del montículo)
    T extraerMin() {
        if (estaVacia()) throw std::underflow_error("El MinHeap esta vacio.");
        T minimo = datos[0];
        count--;
        if (count > 0) {
            datos[0] = datos[count];
            hundir(0);
        }
        return minimo;
    }

    // Indica si el montículo está vacío
    bool estaVacia() const { return count == 0; }

    // Devuelve la cantidad de elementos almacenados
    int tamano() const { return count; }
};

/**
 * @brief Tabla Hash con encadenamiento separado para registrar estados cerrados en O(1).
 */
class TablaHashEstados {
private:
    struct NodoHash {
        std::string clave;
        NodoHash* siguiente;
        NodoHash(const std::string& c) : clave(c), siguiente(nullptr) {}
    };

    static const int TAM_TABLA = 10007;
    NodoHash** cubetas;

    // Función de dispersión polinomial para cadenas de tablero serializadas
    unsigned int funcionHash(const std::string& clave) const {
        unsigned int hash = 5381;
        for (size_t i = 0; i < clave.size(); i++) {
            hash = ((hash << 5) + hash) + static_cast<unsigned char>(clave[i]);
        }
        return hash % TAM_TABLA;
    }

public:
    // Constructor: inicializa el arreglo de cubetas en nulo
    TablaHashEstados() {
        cubetas = new NodoHash * [TAM_TABLA];
        for (int i = 0; i < TAM_TABLA; i++) cubetas[i] = nullptr;
    }

    // Destructor: libera todas las listas enlazadas y el arreglo de cubetas
    ~TablaHashEstados() {
        limpiar();
        delete[] cubetas;
    }

    // Verifica en O(1) promedio si un estado ya fue explorado
    bool contiene(const std::string& clave) const {
        unsigned int idx = funcionHash(clave);
        NodoHash* actual = cubetas[idx];
        while (actual != nullptr) {
            if (actual->clave == clave) return true;
            actual = actual->siguiente;
        }
        return false;
    }

    // Inserta un nuevo estado serializado en su cubeta correspondiente
    void insertar(const std::string& clave) {
        if (contiene(clave)) return;
        unsigned int idx = funcionHash(clave);
        NodoHash* nuevo = new NodoHash(clave);
        nuevo->siguiente = cubetas[idx];
        cubetas[idx] = nuevo;
    }

    // Libera todos los nodos almacenados en la tabla
    void limpiar() {
        for (int i = 0; i < TAM_TABLA; i++) {
            NodoHash* actual = cubetas[i];
            while (actual != nullptr) {
                NodoHash* temp = actual;
                actual = actual->siguiente;
                delete temp;
            }
            cubetas[i] = nullptr;
        }
    }
};

#endif#pragma once
