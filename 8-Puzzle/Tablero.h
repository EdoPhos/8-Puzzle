#ifndef TABLERO_H
#define TABLERO_H

#include <string>
/*Clase que modela el tablero de 3x3
  el valor 0 representa el espacio vacio*/

class Tablero {
private:
	int matriz[3][3];

public:
	//constructor inicial 
	Tablero();
	//constructor que inicia el tablero a partir de la matriz de 3x3
	Tablero(const int datos[3][3]);

	//configuraciones para un tablero con solucion en espiral y clasica
	void configMetaClasi();
	void configMetaEsp();

	//devuelve valor numerico guardado en la fila y columna
	int ObtVal(int fila, int col) const;
	//asigna un valor en la fila y columna 
	void establecerVal(int fila, int col, int valor);
	//encunetra la fila y columna donde esta el espacio vacio
	bool enconVacio(int& filaVacia, int& colVacia)const;
	//verifica si es adyacente al espacio vacio
	bool esAdyacenteAlVacio(int fila, int col)const;
	//movimiento
	bool moverFicha(int fila, int col);
	//genera un tablero aleatorio con solucion partiendo de la meta indicada
	void generarAleatorio(const Tablero& metaObjetivo, int pasosMezcla = 30);
	//determina di existe un trazo a la solucion contando inversores
	bool esResoluble(const Tablero& meta) const;
	//calcual la distancia manhattan respecto a meta
	int calcularManhattan(const Tablero& meta) const;
	//convierte la matriz en cadena 
	std::string serializar()const;

	bool operator==(const Tablero& otro)const;
	bool operator!=(const Tablero& otro)const;
};
#endif // !TABLERO_H

