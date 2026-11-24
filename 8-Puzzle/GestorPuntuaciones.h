#ifndef GESTOR_PUNTUACIONES_H
#define GESTOR_PUNTUACIONES_H

#include <string>

/**
 Estructura que almacena los datos de un jugador en el historial.
 */
struct RegistroJugador {
    std::string alias;
    int puntuacion;
    std::string fecha;
};

/**
 Clase encargada de leer, guardar, acumular y ordenar puntuaciones
 * desde un archivo de texto utilizando memoria dinámica y HeapSort.
 */
class GestorPuntuaciones {
private:
    std::string nombreArchivo;
    RegistroJugador* registros;
    int cantidad;
    int capacidad;

    // Duplica la capacidad del arreglo dinámico cuando se llena
    void redimensionar();

    // Mantiene la propiedad de montículo mínimo (Min-Heap) en el subárbol con raíz en i
    void heapify(RegistroJugador* arr, int n, int i);

    // Ordena el arreglo de registros de mayor a menor puntuación usando HeapSort
    void heapSort(RegistroJugador* arr, int n);

    // Obtiene la fecha actual del sistema en formato DD/MM/AAAA
    std::string obtenerFechaActual() const;

public:
    // Constructor: reserva memoria inicial y carga los registros existentes del archivo
    GestorPuntuaciones(const std::string& archivo = "puntuaciones.txt");

    // Destructor: libera la memoria dinámica del arreglo de registros
    ~GestorPuntuaciones();

    // Lee los registros almacenados en el archivo de texto y los ordena
    void cargarDesdeArchivo();

    // Sobrescribe el archivo de texto con todos los registros actualizados
    void guardarEnArchivo() const;

    // Suma puntos al alias si ya existe o crea un nuevo registro con la fecha de hoy
    void registrarPuntos(const std::string& alias, int puntosGanados);

    // Ejecuta el ordenamiento descendente sobre los registros en memoria
    void ordenarMayorAMenor();

    // Devuelve el número total de jugadores registrados
    int obtenerCantidad() const { return cantidad; }

    // Devuelve una referencia constante al registro ubicado en la posición indicada
    const RegistroJugador& obtenerRegistro(int indice) const;
};

#endif