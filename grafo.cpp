#include "grafo.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <iomanip>

using namespace std;

bool cargarGrafoTSV(const string& nombreArchivo,
                    vector<vector<Arista>>& grafo,
                    vector<string>& paraderos) {
    ifstream archivo(nombreArchivo);
    if (!archivo.is_open()) {
        cerr << "Error: No se pudo abrir el archivo '" << nombreArchivo << "'.\n";
        return false;
    }

    unordered_map<string, int> mapaIds;
    string linea;

    // Omitir la cabecera (Origen \t Destino \t Minutos)
    getline(archivo, linea);

    while (getline(archivo, linea)) {
        if (!linea.empty() && linea.back() == '\r') {
            linea.pop_back(); // Compatibilidad con saltos de linea de Windows
        }
        if (linea.empty()) continue;

        stringstream ss(linea);
        string origenStr, destinoStr, tiempoStr;

        if (getline(ss, origenStr, '\t') &&
            getline(ss, destinoStr, '\t') &&
            getline(ss, tiempoStr, '\t')) {

            int minutos = stoi(tiempoStr);

            if (mapaIds.find(origenStr) == mapaIds.end()) {
                mapaIds[origenStr] = static_cast<int>(paraderos.size());
                paraderos.push_back(origenStr);
                grafo.emplace_back();
            }

            if (mapaIds.find(destinoStr) == mapaIds.end()) {
                mapaIds[destinoStr] = static_cast<int>(paraderos.size());
                paraderos.push_back(destinoStr);
                grafo.emplace_back();
            }

            int u = mapaIds[origenStr];
            int v = mapaIds[destinoStr];

            // Grafo no dirigido (conexion bidireccional)
            grafo[u].push_back({v, minutos});
            grafo[v].push_back({u, minutos});
        }
    }

    archivo.close();
    return !paraderos.empty();
}

void mostrarParaderos(const vector<string>& paraderos) {
    cout << "\nParaderos disponibles en Arequipa:\n";
    for (size_t i = 0; i < paraderos.size(); i++) {
        cout << "  [" << setw(2) << i << "] " << paraderos[i] << "\n";
    }
}

void imprimirResultado(const string& titulo,
                       const ResultadoRuta& res,
                       const vector<string>& paraderos) {
    cout << "\n--- " << titulo << " ---\n";
    if (!res.encontrado) {
        cout << "No existe una ruta disponible entre los paraderos seleccionados.\n";
        return;
    }

    cout << "Ruta: ";
    for (size_t i = 0; i < res.camino.size(); i++) {
        cout << paraderos[res.camino[i]];
        if (i + 1 < res.camino.size()) cout << " -> ";
    }
    cout << "\nCantidad de tramos: " << res.tramos << "\n";
    cout << "Tiempo estimado total: " << res.tiempoTotal << " minutos\n";
}