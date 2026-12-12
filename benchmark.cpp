#include "benchmark.h"
#include "algoritmos.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <random>

using namespace std;

vector<vector<Arista>> generarGrafoAleatorio(int numVertices,
                                             int aristasExtraPorNodo,
                                             int& totalAristas) {
    vector<vector<Arista>> grafo(numVertices);
    mt19937 rng(42); // Semilla fija para resultados reproducibles
    uniform_int_distribution<int> distPeso(1, 30);
    uniform_int_distribution<int> distNodo(0, numVertices - 1);

    totalAristas = 0;

    //Garantiza conectividad formando un camino base
    for (int i = 0; i < numVertices - 1; i++) {
        int peso = distPeso(rng);
        grafo[i].push_back({i + 1, peso});
        grafo[i + 1].push_back({i, peso});
        totalAristas++;
    }

    //Agrega aristas aleatorias adicionales
    for (int i = 0; i < numVertices; i++) {
        for (int k = 0; k < aristasExtraPorNodo; k++) {
            int destino = distNodo(rng);
            if (destino != i) {
                int peso = distPeso(rng);
                grafo[i].push_back({destino, peso});
                grafo[destino].push_back({i, peso});
                totalAristas++;
            }
        }
    }

    return grafo;
}

void ejecutarBenchmark() {
    vector<int> tamanos = {1000, 5000, 15000};
    const int REPETICIONES = 10;

    cout << "       PRUEBAS EXPERIMENTALES (PROMEDIO DE " << REPETICIONES << " EJECUCIONES)\n";
    cout << left << setw(12) << "Vertices(V)"
         << setw(14) << "Aristas(E)"
         << setw(18) << "BFS (ms)"
         << setw(18) << "Dijkstra (ms)" << "\n";

    volatile int control = 0; // Evita que el compilador omita las llamadas en -O2

    for (int V : tamanos) {
        int E = 0;
        vector<vector<Arista>> grafo = generarGrafoAleatorio(V, 3, E);
        int origen = 0;
        int destino = V - 1;

        double tiempoTotalBFS = 0.0;
        double tiempoTotalDijkstra = 0.0;

        for (int r = 0; r < REPETICIONES; r++) {
            auto inicioBFS = chrono::high_resolution_clock::now();
            ResultadoRuta rBFS = ejecutarBFS(origen, destino, grafo);
            auto finBFS = chrono::high_resolution_clock::now();
            tiempoTotalBFS += chrono::duration<double, milli>(finBFS - inicioBFS).count();
            control += rBFS.tramos;

            auto inicioD = chrono::high_resolution_clock::now();
            ResultadoRuta rD = ejecutarDijkstra(origen, destino, grafo);
            auto finD = chrono::high_resolution_clock::now();
            tiempoTotalDijkstra += chrono::duration<double, milli>(finD - inicioD).count();
            control += rD.tiempoTotal;
        }

        cout << left << setw(12) << V
             << setw(14) << E
             << fixed << setprecision(4)
             << setw(18) << (tiempoTotalBFS / REPETICIONES)
             << setw(18) << (tiempoTotalDijkstra / REPETICIONES) << "\n";
    }
}