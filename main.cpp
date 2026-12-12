#include "grafo.h"
#include "algoritmos.h"
#include "benchmark.h"
#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main() {
    vector<vector<Arista>> grafo;
    vector<string> paraderos;

    if (!cargarGrafoTSV("rutas_arequipa.tsv", grafo, paraderos)) {
        return 1;
    }

    int opcionMenu = 0;
    do {
        cout << "   AREQUIPARUTA - OPTIMIZADOR DE TRASLADOS    \n";
        cout << "  1. Buscar y comparar ruta en Arequipa (BFS vs Dijkstra)\n";
        cout << "  2. Ejecutar pruebas de rendimiento (3 tamanos de grafo)\n";
        cout << "  3. Salir\n";
        cout << "Seleccione una opcion: ";
        cin >> opcionMenu;

        if (opcionMenu == 1) {
            mostrarParaderos(paraderos);
            int origen, destino;
            cout << "\nIngrese el numero del paradero de origen (0-" << paraderos.size() - 1 << "): ";
            cin >> origen;
            cout << "Ingrese el numero del paradero de destino (0-" << paraderos.size() - 1 << "): ";
            cin >> destino;

            if (origen < 0 || origen >= static_cast<int>(paraderos.size()) ||
                destino < 0 || destino >= static_cast<int>(paraderos.size())) {
                cout << "Error: paradero invalido.\n";
                continue;
            }

            ResultadoRuta resBFS = ejecutarBFS(origen, destino, grafo);
            ResultadoRuta resDijkstra = ejecutarDijkstra(origen, destino, grafo);

            imprimirResultado("BFS (MENOR CANTIDAD DE TRAMOS)", resBFS, paraderos);
            imprimirResultado("DIJKSTRA (MENOR TIEMPO ESTIMADO)", resDijkstra, paraderos);
        } else if (opcionMenu == 2) {
            ejecutarBenchmark();
        } else if (opcionMenu != 3) {
            cout << "Opcion no valida.\n";
        }
    } while (opcionMenu != 3);

    return 0;
}