#ifndef GRAFO_H
#define GRAFO_H

#include <vector>
#include <string>

const int INF = 1e9;

// Representa una conexion hacia un paradero vecino con su tiempo en minutos
struct Arista {
    int destino;
    int tiempo;
};

// Almacena el resultado de una busqueda de ruta
struct ResultadoRuta {
    bool encontrado = false;
    std::vector<int> camino;
    int tiempoTotal = 0;
    int tramos = 0;
};

bool cargarGrafoTSV(const std::string& nombreArchivo,
                    std::vector<std::vector<Arista>>& grafo,
                    std::vector<std::string>& paraderos);

void mostrarParaderos(const std::vector<std::string>& paraderos);

void imprimirResultado(const std::string& titulo,
                       const ResultadoRuta& res,
                       const std::vector<std::string>& paraderos);

#endif 