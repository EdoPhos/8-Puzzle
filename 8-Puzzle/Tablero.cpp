#include "Tablero.h"
#include <cstdlib>
#include <cmath>
#include <stdexcept>

//inicia el tablero
Tablero::Tablero() {
	configMetaClasi();
}

//copia valores de un arreglo 3x3 a la matriz
Tablero::Tablero(const int datos[3][3]) {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			matriz[i][j] = datos[i][j];
		}
	}
}

//crea el orden lineal
void Tablero::configMetaClasi() {
	int contador = 1;
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			matriz[i][j] = (contador < 9) ? contador++ : 0;
		}
	}
}

//crea el orden espiral
void Tablero::configMetaEsp(){
	const int espiarl[3][3] = {
		{1,2,3},{8,0,4},{7,6,5}
	};
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			matriz[i][j] = espiarl[i][j];
			}
		}
	}

//retorna el elemento en la fila y columna excepto si los indices son invlaidos
int Tablero::ObtVal(int fila, int col) const {
	if (fila < 0 || fila >= 3 || col < 0 || col >= 3) {
		throw std::out_of_range("Indice de tablero fuera de rango, ");
	}
	return matriz[fila][col];

}

//modifica el elemento en la fila y columna 
void Tablero::establecerVal(int fila, int col, int valor) {
	if (fila < 0 || fila >= 3 || col < 0 || col >= 3) {
		throw std::out_of_range("Indice de tablero fuera de rango.");
	}
	matriz[fila][col] = valor;
}

//busca el 0 en la matriz y guarda su posiscion en filaVacia y colVacia
bool Tablero::enconVacio(int& filaVacia, int& colVacia) const {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			if (matriz[i][j] == 0) {
				filaVacia = i;
				colVacia = j;
				return true;
			}
		}
	}
	return false;
}

//comprueba la distancia Manhattan entre fila, columna y el hueco sea 1
bool Tablero::esAdyacenteAlVacio(int fila, int col) const {
	int fVacio, cVacio;
	if (!enconVacio(fVacio, cVacio))
		return false;
	int dist = std::abs(fila - fVacio) + std::abs(col - cVacio);
	return dist == 1;
}

//intercambia la ficha seleccionada con el esapcio vacio si es un movimiento valido
bool Tablero::moverFicha(int fila, int col) {
	if (fila < 0 || fila >= 3 || col < 0 || col >= 3) return false;
	if (!esAdyacenteAlVacio(fila, col)) return false;

	int fVacio, cVacio;
	enconVacio(fVacio, cVacio);
	matriz[fVacio][cVacio] = matriz[fila][col];
	matriz[fila][col] = 0;
	return true;
}

// Parte de 'metaObjetivo' y realiza movimientos aleatorios válidos para asegurar solubilidad
void Tablero::generarAleatorio(const Tablero& metaObjetivo, int pasosMezcla) {
	*this = metaObjetivo;

	int df[4] = { -1, 1, 0, 0 };
	int dc[4] = { 0, 0, -1, 1 };
	int ultimaDir = -1;

	for (int p = 0; p < pasosMezcla; p++) {
		int fV, cV;
		enconVacio(fV, cV);
		int dir = std::rand() % 4;
		if ((dir == 0 && ultimaDir == 1) || (dir == 1 && ultimaDir == 0) ||(dir == 2 && ultimaDir == 3) || (dir == 3 && ultimaDir == 2)) {
			dir = (dir + 1) % 4;
		}
		int nf = fV + df[dir];
		int nc = cV + dc[dir];
		if (nf >= 0 && nf < 3 && nc >= 0 && nc < 3) {
			moverFicha(nf, nc);
			ultimaDir = dir;
		}
	}
}

// Verifica si la paridad de inversiones relativas respecto a 'meta' es par
bool Tablero::esResoluble(const Tablero& meta) const {
	int ordenMeta[9];
	int idx = 0;
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			int val = meta.matriz[i][j];
			if (val != 0) ordenMeta[val] = idx++;
		}
	}

	int lista[8];
	int k = 0;
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			int val = matriz[i][j];
			if (val != 0) lista[k++] = ordenMeta[val];
		}
	}

	int inversiones = 0;
	for (int i = 0; i < 8; i++) {
		for (int j = i + 1; j < 8; j++) {
			if (lista[i] > lista[j]) inversiones++;
		}
	}
	return (inversiones % 2 == 0);
}

// Calcula h(n) = sum(|fila_actual - fila_meta| + |col_actual - col_meta|) para fichas 1..8
int Tablero::calcularManhattan(const Tablero& meta) const {
	int filaMeta[9] = { 0 };
	int colMeta[9] = { 0 };

	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			int val = meta.matriz[i][j];
			filaMeta[val] = i;
			colMeta[val] = j;
		}
	}

	int distancia = 0;
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			int val = matriz[i][j];
			if (val != 0) {
				distancia += std::abs(i - filaMeta[val]) + std::abs(j - colMeta[val]);
			}
		}
	}
	return distancia;
}

// Serializa el estado del tablero en un string compacto de 9 dígitos
std::string Tablero::serializar() const {
	std::string s = "";
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			s += static_cast<char>('0' + matriz[i][j]);
		}
	}
	return s;
}

// Compara celda por celda si dos tableros son idénticos
bool Tablero::operator==(const Tablero& otro) const {
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			if (matriz[i][j] != otro.matriz[i][j]) return false;
	return true;
}

// Retorna true si los tableros difieren en al menos una celda
bool Tablero::operator!=(const Tablero& otro) const {
	return !(*this == otro);
}