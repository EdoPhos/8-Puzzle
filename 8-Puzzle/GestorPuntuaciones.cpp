#include "GestorPuntuaciones.h"
#include <fstream>
#include <ctime>
#include <stdexcept>

// Inicializa el arreglo dinámico y carga automáticamente las puntuaciones previas
GestorPuntuaciones::GestorPuntuaciones(const std::string& archivo)
    : nombreArchivo(archivo), cantidad(0), capacidad(20) {
    registros = new RegistroJugador[capacidad];
    cargarDesdeArchivo();
}

// Libera el arreglo dinámico asignado para evitar fugas de memoria
GestorPuntuaciones::~GestorPuntuaciones() {
    delete[] registros;
}

// Amplía al doble el tamaño del arreglo dinámico copiando los elementos existentes
void GestorPuntuaciones::redimensionar() {
    int nuevaCap = capacidad * 2;
    RegistroJugador* nuevo = new RegistroJugador[nuevaCap];
    for (int i = 0; i < cantidad; i++) {
        nuevo[i] = registros[i];
    }
    delete[] registros;
    registros = nuevo;
    capacidad = nuevaCap;
}

// Consulta el reloj del sistema y formatea la fecha como DD/MM/AAAA
std::string GestorPuntuaciones::obtenerFechaActual() const {
    std::time_t t = std::time(nullptr);
    std::tm tmLocal;
    localtime_s(&tmLocal, &t);
    char buffer[20];
    std::strftime(buffer, sizeof(buffer), "%d/%m/%Y", &tmLocal);
    return std::string(buffer);
}

// Abre el archivo de texto, lee cada línea (alias, puntos, fecha) y ordena el arreglo
void GestorPuntuaciones::cargarDesdeArchivo() {
    cantidad = 0;
    std::ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) return; // Si aún no existe el archivo, se creará al guardar

    std::string alias, fecha;
    int puntos;
    while (archivo >> alias >> puntos >> fecha) {
        if (cantidad == capacidad) redimensionar();
        registros[cantidad++] = { alias, puntos, fecha };
    }
    archivo.close();
    ordenarMayorAMenor();
}

// Guarda en el archivo de texto el listado actualizado de jugadores y sus puntajes
void GestorPuntuaciones::guardarEnArchivo() const {
    std::ofstream archivo(nombreArchivo);
    if (!archivo.is_open()) return;

    for (int i = 0; i < cantidad; i++) {
        archivo << registros[i].alias << " "
            << registros[i].puntuacion << " "
            << registros[i].fecha << "\n";
    }
    archivo.close();
}

// Acumula puntos si el alias ya está registrado o inserta un jugador nuevo, y guarda
void GestorPuntuaciones::registrarPuntos(const std::string& alias, int puntosGanados) {
    std::string aliasLimpio = alias.empty() ? "Jugador" : alias;
    for (size_t i = 0; i < aliasLimpio.size(); i++) {
        if (aliasLimpio[i] == ' ') aliasLimpio[i] = '_';
    }

    std::string hoy = obtenerFechaActual();
    for (int i = 0; i < cantidad; i++) {
        if (registros[i].alias == aliasLimpio) {
            registros[i].puntuacion += puntosGanados;
            registros[i].fecha = hoy;
            ordenarMayorAMenor();
            guardarEnArchivo();
            return;
        }
    }

    if (cantidad == capacidad) redimensionar();
    registros[cantidad++] = { aliasLimpio, puntosGanados, hoy };
    ordenarMayorAMenor();
    guardarEnArchivo();
}

// Reacomoda un nodo en el Min-Heap para dejar los puntajes menores al final del arreglo
void GestorPuntuaciones::heapify(RegistroJugador* arr, int n, int i) {
    int menor = i;
    int izq = 2 * i + 1;
    int der = 2 * i + 2;

    if (izq < n && arr[izq].puntuacion < arr[menor].puntuacion) menor = izq;
    if (der < n && arr[der].puntuacion < arr[menor].puntuacion) menor = der;

    if (menor != i) {
        RegistroJugador temp = arr[i];
        arr[i] = arr[menor];
        arr[menor] = temp;
        heapify(arr, n, menor);
    }
}

// Algoritmo HeapSort implementado manualmente para ordenar de mayor a menor puntuación
void GestorPuntuaciones::heapSort(RegistroJugador* arr, int n) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }
    for (int i = n - 1; i > 0; i--) {
        RegistroJugador temp = arr[0];
        arr[0] = arr[i];
        arr[i] = temp;
        heapify(arr, i, 0);
    }
}

// Invoca HeapSort cuando hay más de un jugador registrado
void GestorPuntuaciones::ordenarMayorAMenor() {
    if (cantidad > 1) {
        heapSort(registros, cantidad);
    }
}

// Retorna el registro en 'indice' validando que esté dentro de los límites del arreglo
const RegistroJugador& GestorPuntuaciones::obtenerRegistro(int indice) const {
    if (indice < 0 || indice >= cantidad) {
        throw std::out_of_range("Indice de jugador fuera de rango.");
    }
    return registros[indice];
}