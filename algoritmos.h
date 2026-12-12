#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "grafo.h"
#include <vector>

// Busqueda en Anchura BFS menor cantidad de tramos - O(V + E)
ResultadoRuta ejecutarBFS(int origen, int destino, const std::vector<std::vector<Arista>>& grafo);

// Algoritmo de Dijkstra Estrategia Greedy menor tiempo en minutos - O((V + E) log V)
ResultadoRuta ejecutarDijkstra(int origen, int destino, const std::vector<std::vector<Arista>>& grafo);

#endif 