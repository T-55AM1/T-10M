#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib> // Para system("cls")

using namespace std;

#define NODOS 5

// Estructura clásica C++98 para representar una Arista (conexión entre nodos)
struct Arista {
    int u, v, peso;
};

// Estructura para el manejo de conjuntos disjuntos (Union-Find)
struct DisjointSet {
    int padre[NODOS];
    void inicializar() {
        for (int i = 0; i < NODOS; i++) padre[i] = i;
    }
    int buscar(int i) {
        if (padre[i] == i) return i;
        return buscar(padre[i]);
    }
    void unir(int i, int j) {
        int raizI = buscar(i);
        int raizJ = buscar(j);
        padre[raizI] = raizJ;
    }
};

// Funciones de comparación para ordenar las aristas (Compatibles con std::sort de C++98)
bool compararMinimo(const Arista& a, const Arista& b) {
    return a.peso < b.peso;
}

bool compararMaximo(const Arista& a, const Arista& b) {
    return a.peso > b.peso;
}

// Función auxiliar para redibujar el grafo mostrando las conexiones seleccionadas (Puntos Extras)
void dibujarGrafoKruskal(const vector<Arista>& arbol) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif

    cout << "=========================================================" << endl;
    cout << "     SIMULADOR GRAFICO: ARBOL DE COSTE DE KRUSKAL        " << endl;
    cout << "=========================================================" << endl;

    // Verificar qué aristas ya pertenecen al árbol construido por Kruskal
    bool AB = false, AC = false, BC = false, AD = false, CE = false;
    for (size_t i = 0; i < arbol.size(); i++) {
        int u = arbol[i].u; int v = arbol[i].v;
        if ((u == 0 && v == 1) || (u == 1 && v == 0)) AB = true;
        if ((u == 0 && v == 2) || (u == 2 && v == 0)) AC = true;
        if ((u == 1 && v == 2) || (u == 2 && v == 1)) BC = true;
        if ((u == 0 && v == 3) || (u == 3 && v == 0)) AD = true;
        if ((u == 2 && v == 4) || (u == 4 && v == 2)) CE = true;
    }

    // Dibujo del Grafo en Arte ASCII dinámico
    cout << "         ( B ) " << endl;
    cout << "        " << (AB ? " // " : " /  ") << " " << (BC ? " \\\\ " : "  \\ ") << endl;
    cout << "     2 " << (AB ? "//   " : "/    ") << " " << (BC ? "   \\\\ 3" : "    \\") << endl;
    cout << "      " << (AB ? "//     " : "/      ") << " " << (BC ? "     \\\\" : "      \\") << endl;

    cout << " ( A ) " << (AC ? "[=======]" : "---------") << " ( C ) " << endl;
    cout << "        " << "    4    " << (CE ? " \\\\ " : "  \\ ") << endl;
    
    cout << "   " << (AD ? "||" : " |") << "               " << (CE ? "   \\\\ 5" : "    \\") << endl;
    cout << " 7 " << (AD ? "||" : " |") << "                " << (CE ? "     \\\\" : "      \\") << endl;
    
    cout << " ( D )                 ( E ) " << endl;
    cout << "=========================================================" << endl;
}

// Muestra el estado del proceso en cada paso
void mostrarPasoKruskal(Arista actual, bool aceptada, const vector<Arista>& arbol) {
    dibujarGrafoKruskal(arbol);
    cout << ">> Evaluando Arista: " << (char)('A' + actual.u) << " --- " << (char)('A' + actual.v) 
         << " (Peso: " << actual.peso << ")" << endl;
    
    if (aceptada) {
        cout << "   STATUS: ¡ACEPTADA! No forma ciclos en el arbol." << endl;
    } else {
        cout << "   STATUS: RECHAZADA. Los nodos ya estan conectados (formaria un ciclo)." << endl;
    }
    
    cout << "\nAristas en el arbol actualmente: " << arbol.size() << " de " << NODOS - 1 << " requeridas." << endl;
    cout << "---------------------------------------------------------\n";
    cout << "Presione ENTER para continuar al siguiente paso...";
    cin.get(); 
}

// Algoritmo de Kruskal principal con simulación integrada
void kruskalSimulador(vector<Arista>& aristas, bool esMinimo) {
    // 1. Ordenar las aristas según la elección del usuario
    if (esMinimo) {
        sort(aristas.begin(), aristas.end(), compararMinimo);
    } else {
        sort(aristas.begin(), aristas.end(), compararMaximo);
    }

    DisjointSet ds;
    ds.inicializar();
    
    vector<Arista> arbolResultado;

    // Estado inicial de la simulación
    dibujarGrafoKruskal(arbolResultado);
    cout << "Aristas ordenadas listas en la lista de espera." << endl;
    cout << "Presione ENTER para iniciar el analisis paso a paso...";
    cin.get();

    // 2. Procesar las aristas una por una
    for (size_t i = 0; i < aristas.size(); i++) {
        // Detener el algoritmo si ya encontramos las aristas suficientes para cubrir los nodos
        if (arbolResultado.size() == NODOS - 1) break;

        Arista actual = aristas[i];
        int conjuntoU = ds.buscar(actual.u);
        int conjuntoV = ds.buscar(actual.v);

        // Si los conjuntos son diferentes, no hay ciclo
        if (conjuntoU != conjuntoV) {
            arbolResultado.push_back(actual);
            ds.unir(conjuntoU, conjuntoV);
            
            // Muestra el paso indicando que la arista fue aceptada
            mostrarPasoKruskal(actual, true, arbolResultado);
        } else {
            // Muestra el paso indicando que la arista fue rechazada
            mostrarPasoKruskal(actual, false, arbolResultado);
        }
    }

    // Pantalla Final de Resultados Consolidados
    dibujarGrafoKruskal(arbolResultado);
    cout << "=========================================================" << endl;
    cout << "   SIMULACION COMPLETA - ARBOL DE " << (esMinimo ? "MINIMO" : "MAXIMO") << " COSTE" << endl;
    cout << "=========================================================" << endl;
    cout << "Aristas elegidas definitivas:" << endl;
    int costoTotal = 0; // Corregido: Ahora coincide exactamente con las lineas siguientes
    for (size_t i = 0; i < arbolResultado.size(); i++) {
        cout << "  Arista: " << (char)('A' + arbolResultado[i].u) << " --- " 
             << (char)('A' + arbolResultado[i].v) << " (Peso: " << arbolResultado[i].peso << ")" << endl;
        costoTotal += arbolResultado[i].peso;
    }
    cout << "---------------------------------------------------------" << endl;
    cout << " Costo total del Arbol de Kruskal = " << costoTotal << endl;
    cout << "=========================================================" << endl;
}

int main() {
    // Definimos la lista de aristas de nuestro grafo de prueba
    // Mapeo de nodos: 0=A, 1=B, 2=C, 3=D, 4=E
    vector<Arista> aristas;
    
    Arista e1 = {0, 1, 2}; aristas.push_back(e1); // A - B (2)
    Arista e2 = {0, 2, 4}; aristas.push_back(e2); // A - C (4)
    Arista e3 = {0, 3, 7}; aristas.push_back(e3); // A - D (7)
    Arista e4 = {1, 2, 3}; aristas.push_back(e4); // B - C (3)
    Arista e5 = {2, 4, 5}; aristas.push_back(e5); // C - E (5)

    int opcion = 0;
    while (opcion != 1 && opcion != 2) {
        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif
        cout << "================================================" << endl;
        cout << "       MENU PRINCIPAL: SIMULADOR DE KRUSKAL     " << endl;
        cout << "================================================" << endl;
        cout << " 1. Generar Arbol Parcial de MINIMO Coste" << endl;
        cout << " 2. Generar Arbol Parcial de MAXIMO Coste" << endl;
        cout << " Elija una opcion (1-2): ";
        cin >> opcion;
        cin.ignore(); // Limpiar el buffer del ENTER anterior
    }

    // Ejecutar el simulador con base en la selección del usuario
    bool elegirMinimo = (opcion == 1);
    kruskalSimulador(aristas, elegirMinimo);

    // Evita el cierre de consola brusco en Dev-C++
    cout << "\nPresione ENTER para salir del simulador...";
    cin.get();

    return 0;
}

