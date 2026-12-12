#ifndef BENCHMARK_H
#define BENCHMARK_H

#include "grafo.h"
#include <vector>

std::vector<std::vector<Arista>> generarGrafoAleatorio(int numVertices,
                                                       int aristasExtraPorNodo,
                                                       int& totalAristas);

void ejecutarBenchmark();

#endif 