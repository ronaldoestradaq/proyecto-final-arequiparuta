# proyecto-final-arequiparuta

**Estudiante:** Ronaldo José Estrada Quicaño  
**Docente:** Josue Miguel Flores Parra  

## Descripción

**ArequipaRuta** es una aplicación de consola modular en C++ que modela la red de transporte público urbano de Arequipa Metropolitana mediante un grafo no dirigido y ponderado. Permite calcular y comparar automáticamente la mejor ruta entre dos paraderos según dos criterios:

1. **Menor cantidad de tramos / transbordos:** implementado desde cero con **BFS** (*Breadth-First Search*) en O(V + E).
2. **Menor tiempo estimado de viaje (minutos):** implementado desde cero con **Dijkstra** (estrategia Voraz / *Greedy* con *min-heap*) en O((V + E) \log V).

## Cómo compilar y ejecutar

### Requisitos
* Compilador de C++ con soporte para C++11 o superior (`g++` / MinGW en Windows).
* El archivo `rutas_arequipa.tsv` debe estar en la misma carpeta donde se ejecuta el programa.
* Ejecutar los comandos en bash o la terminal de vs code:
* g++ -O2 main.cpp grafo.cpp algoritmos.cpp benchmark.cpp -o arequipa_ruta
* ./arequipa_ruta
