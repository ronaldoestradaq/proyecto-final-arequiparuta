#include "algoritmos.h"
#include <queue>
#include <algorithm>
#include <functional>

using namespace std;

// BUSQUEDA EN ANCHURA (BFS)
// Encuentra la ruta con la menor cantidad de tramos/transbordos.
// Complejidad temporal: O(V + E) usando lista de adyacencia y cola FIFO.
ResultadoRuta ejecutarBFS(int origen, int destino, const vector<vector<Arista>>& grafo) {
    int n = static_cast<int>(grafo.size());
    vector<bool> visitado(n, false);   // Evita procesar el mismo paradero dos veces
    vector<int> padre(n, -1);          // Guarda el predecesor para reconstruir la ruta
    vector<int> tiempoArista(n, 0);    // Guarda los minutos del tramo usado para llegar a cada nodo
    queue<int> cola;                   // Estructura FIFO para explorar el grafo por niveles

    visitado[origen] = true;
    cola.push(origen);

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();

        // Al llegar al destino por primera vez se garantiza la menor cantidad de tramos
        if (u == destino) break;

        // Explorar todos los paraderos conectados directamente a u
        for (const auto& arista : grafo[u]) {
            int v = arista.destino;
            if (!visitado[v]) {
                visitado[v] = true;
                padre[v] = u;
                tiempoArista[v] = arista.tiempo;
                cola.push(v);
            }
        }
    }

    ResultadoRuta res;
    if (!visitado[destino]) return res;

    // Reconstruccion del camino retrocediendo desde el destino hasta el origen
    res.encontrado = true;
    for (int actual = destino; actual != -1; actual = padre[actual]) {
        res.camino.push_back(actual);
        if (actual != origen) {
            res.tiempoTotal += tiempoArista[actual];
        }
    }
    reverse(res.camino.begin(), res.camino.end());
    res.tramos = static_cast<int>(res.camino.size()) - 1;
    return res;
}

// ALGORITMO DE DIJKSTRA (Estrategia Voraz / Greedy)
// Encuentra la ruta con el menor tiempo estimado total en minutos.
// Complejidad temporal: O((V + E) log V) usando cola de prioridad (min-heap).
ResultadoRuta ejecutarDijkstra(int origen, int destino, const vector<vector<Arista>>& grafo) {
    int n = static_cast<int>(grafo.size());
    vector<int> dist(n, INF);          // Tiempo minimo acumulado conocido hacia cada paradero
    vector<int> padre(n, -1);          // Predecesor en la ruta optima
    vector<bool> visitado(n, false);   // Marca los nodos cuyo tiempo minimo ya es definitivo

    // Min-heap que prioriza siempre el paradero con menor tiempo acumulado: minutos, nodo
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[origen] = 0;
    pq.push({0, origen});

    while (!pq.empty()) {
        // Decision Greedy: seleccionar el paradero no visitado mas cercano al origen
        int u = pq.top().second;
        pq.pop();

        // Ignorar entradas obsoletas que quedaron en la cola de prioridad
        if (visitado[u]) continue;
        visitado[u] = true;

        // Al marcar el destino como visitado, su tiempo minimo ya esta garantizado
        if (u == destino) break;

        //verifica si pasar por u mejora el tiempo hacia sus vecinos
        for (const auto& arista : grafo[u]) {
            int v = arista.destino;
            int peso = arista.tiempo;

            if (!visitado[v] && dist[u] + peso < dist[v]) {
                dist[v] = dist[u] + peso;
                padre[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    ResultadoRuta res;
    if (dist[destino] == INF) return res;

    // Reconstruccion del camino optimo desde el destino hasta el origen
    res.encontrado = true;
    res.tiempoTotal = dist[destino];
    for (int actual = destino; actual != -1; actual = padre[actual]) {
        res.camino.push_back(actual);
    }
    reverse(res.camino.begin(), res.camino.end());
    res.tramos = static_cast<int>(res.camino.size()) - 1;
    return res;
}