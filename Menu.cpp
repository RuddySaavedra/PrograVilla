#include "Menu.h"
#include "PrograVillaFunciones.h"
#include "Utilidades.h"
#include <iostream>
#include <fstream>

using namespace std;

void pausarConEnter() {
    cout << "\nPresione ENTER para continuar...";
    cin.ignore(10000, '\n');
}

void mostrarMenuPrincipal() {
    cout << "\n==================== MENU PRINCIPAL ====================\n";
    cout << "1. Cargar grafo desde archivo\n";
    cout << "2. Crear/configurar grafo manualmente\n";
    cout << "3. Mostrar informacion y lista del grafo\n";
    cout << "4. Operaciones basicas\n";
    cout << "5. Recorridos y rutas\n";
    cout << "6. Algoritmos avanzados\n";
    cout << "7. Guardar grafo en archivo\n";
    cout << "0. Salir\n";
    cout << "Seleccione una opcion: ";
}

void mostrarMenuBasicas() {
    cout << "\n---------------- OPERACIONES BASICAS ----------------\n";
    cout << "1. Insertar vertice\n";
    cout << "2. Insertar arista\n";
    cout << "3. Imprimir lista de adyacencia\n";
    cout << "4. Imprimir adyacencia de un vertice\n";
    cout << "5. Imprimir matriz de adyacencia\n";
    cout << "0. Volver\n";
    cout << "Seleccione una opcion: ";
}

void mostrarMenuRecorridos() {
    cout << "\n---------------- RECORRIDOS Y RUTAS ----------------\n";
    cout << "1. BFS generico\n";
    cout << "2. DFS generico\n";
    cout << "3. buscarSuministrosBFS\n";
    cout << "4. esRutaSeguraDFS\n";
    cout << "5. obtenerCaminoSeguroDFS\n";
    cout << "6. Componentes conexas\n";
    cout << "7. Dijkstra\n";
    cout << "0. Volver\n";
    cout << "Seleccione una opcion: ";
}

void mostrarMenuAvanzados() {
    cout << "\n---------------- ALGORITMOS AVANZADOS ----------------\n";
    cout << "1. Warshall\n";
    cout << "2. Floyd-Warshall\n";
    cout << "0. Volver\n";
    cout << "Seleccione una opcion: ";
}

void crearGrafoManual(Grafo& grafo) {
    string entrada;
    cout << "\nCrear/Configurar grafo manualmente\n";
    cout << "Dirigido? (Si/No): ";
    getline(cin, entrada);
    bool dirigido = textoASiNo(entrada);

    cout << "Ponderado? (Si/No): ";
    getline(cin, entrada);
    bool ponderado = textoASiNo(entrada);

    grafo.limpiar();
    grafo.configurar(dirigido, ponderado);

    cout << "Grafo configurado correctamente.\n";
}

void submenuBasicas(Grafo& grafo) {
    int opcion = -1;
    string label, zr, origen, destino, pesoTexto;

    while (opcion != 0) {
        mostrarMenuBasicas();
        cin >> opcion;
        cin.ignore(10000, '\n');

        switch (opcion) {
        case 1:
            cout << "Label del vertice: ";
            getline(cin, label);
            cout << "Es Zona Roja? (true/false, Si/No): ";
            getline(cin, zr);
            if (grafo.insertarVertice(Dato(trim(label), textoASiNo(zr)))) {
                cout << "Vertice insertado correctamente.\n";
            }
            else {
                cout << "No se pudo insertar el vertice (quizas ya existe).\n";
            }
            break;
        case 2:
            cout << "Origen: ";
            getline(cin, origen);
            cout << "Destino: ";
            getline(cin, destino);
            cout << "Peso: ";
            getline(cin, pesoTexto);
            if (grafo.insertarArista(trim(origen), trim(destino), stringAEntero(pesoTexto))) {
                cout << "Arista insertada correctamente.\n";
            }
            else {
                cout << "No se pudo insertar la arista. Verifique vertices duplicados o inexistentes.\n";
            }
            break;
        case 3:
            grafo.imprimirListaAdyacencia();
            break;
        case 4:
            cout << "Label del vertice: ";
            getline(cin, label);
            grafo.imprimirAdyacenciaDeVertice(trim(label));
            break;
        case 5:
            grafo.imprimirMatrizAdyacencia();
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida.\n";
        }
    }
}

void submenuRecorridos(Grafo& grafo) {
    int opcion = -1;
    string inicio, origen, destino;

    while (opcion != 0) {
        mostrarMenuRecorridos();
        cin >> opcion;
        cin.ignore(10000, '\n');

        switch (opcion) {
        case 1:
            cout << "Vertice inicial BFS: ";
            getline(cin, inicio);
            grafo.BFS(trim(inicio));
            break;
        case 2:
            cout << "Vertice inicial DFS: ";
            getline(cin, inicio);
            grafo.DFS(trim(inicio));
            break;
        case 3:
            cout << "Inicio: ";
            getline(cin, origen);
            cout << "Objetivo: ";
            getline(cin, destino);
            buscarSuministrosBFS(grafo, trim(origen), trim(destino));
            break;
        case 4:
            cout << "Origen: ";
            getline(cin, origen);
            cout << "Destino: ";
            getline(cin, destino);
            esRutaSeguraDFS(grafo, trim(origen), trim(destino));
            break;
        case 5: {
            cout << "Origen: ";
            getline(cin, origen);
            cout << "Destino: ";
            getline(cin, destino);

            string* camino = nullptr;
            int tamCamino = 0;

            cout << "\n===== obtenerCaminoSeguroDFS =====\n";
            bool ok = obtenerCaminoSeguroDFS(grafo, trim(origen), trim(destino), camino, tamCamino);

            if (ok) {
                cout << "Camino seguro encontrado evitando todas las Zonas Rojas:\n";
                imprimirCamino(camino, tamCamino);
                delete[] camino;
            }
            else {
                cout << "No existe un camino seguro entre los vertices dados.\n";
            }
            break;
        }
        case 6:
            grafo.componentesConexas();
            break;
        case 7: {
            cout << "Origen: ";
            getline(cin, origen);
            cout << "Destino: ";
            getline(cin, destino);
            string* camino = nullptr;
            int tam = 0;
            int costo = INF;
            bool ok = grafo.dijkstra(trim(origen), trim(destino), camino, tam, costo);
            cout << "\n===== DIJKSTRA =====\n";
            if (ok) {
                cout << "Ruta con menor numero total de zombies:\n";
                imprimirCamino(camino, tam);
                cout << "Costo total: " << costo << "\n";
                delete[] camino;
            }
            else {
                cout << "No existe ruta entre los vertices dados.\n";
            }
            break;
        }
        case 0:
            break;
        default:
            cout << "Opcion invalida.\n";
        }
    }
}

void submenuAvanzados(Grafo& grafo) {
    int opcion = -1;
    while (opcion != 0) {
        mostrarMenuAvanzados();
        cin >> opcion;
        cin.ignore(10000, '\n');

        switch (opcion) {
        case 1:
            grafo.imprimirWarshall();
            break;
        case 2:
            grafo.imprimirFloydWarshall();
            break;
        case 0:
            break;
        default:
            cout << "Opcion invalida.\n";
        }
    }
}

void crearArchivoEjemploSiNoExiste() {
    ifstream prueba("progra_villa_ejemplo.txt");
    if (prueba.is_open()) {
        prueba.close();
        return;
    }
    prueba.close();

    ofstream archivo("progra_villa_ejemplo.txt");
    if (!archivo.is_open()) return;

    archivo << "Dirigido: No\n";
    archivo << "Ponderado: Si\n";
    archivo << "Vertices:\n";
    archivo << "Refugio Inicial|false\n";
    archivo << "Farmacia|false\n";
    archivo << "Supermercado|false\n";
    archivo << "Hospital|false\n";
    archivo << "Zona Norte|false\n";
    archivo << "Zona Sur|false\n";
    archivo << "Calle Bloqueada|true\n";
    archivo << "Aristas:\n";
    archivo << "Refugio Inicial|Farmacia|2\n";
    archivo << "Refugio Inicial|Supermercado|5\n";
    archivo << "Farmacia|Hospital|2\n";
    archivo << "Supermercado|Hospital|1\n";
    archivo << "Zona Norte|Farmacia|3\n";
    archivo << "Zona Norte|Calle Bloqueada|1\n";
    archivo << "Calle Bloqueada|Zona Sur|1\n";
    archivo << "Hospital|Zona Sur|4\n";
    archivo.close();
}
