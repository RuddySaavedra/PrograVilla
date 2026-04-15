#include "PrograVillaFunciones.h"
#include <iostream>

using namespace std;

void imprimirCamino(const string* camino, int tamCamino) {
    if (camino == nullptr || tamCamino <= 0) {
        cout << "(sin camino)\n";
        return;
    }
    for (int i = 0; i < tamCamino; i++) {
        cout << camino[i];
        if (i < tamCamino - 1) cout << " -> ";
    }
    cout << "\n";
}

bool buscarSuministrosBFS(Grafo& grafo, const string& refugioInicial, const string& hospital) {
    string* camino = nullptr;
    int tamCamino = 0;

    bool existe = grafo.obtenerCaminoBFS(refugioInicial, hospital, camino, tamCamino);
    cout << "\n===== buscarSuministrosBFS =====\n";
    if (!existe) {
        cout << "No existe ruta desde '" << refugioInicial << "' hasta '" << hospital << "'.\n";
        return false;
    }

    cout << "Ruta con menor cantidad de calles atravesadas:\n";
    imprimirCamino(camino, tamCamino);
    cout << "Calles recorridas: " << (tamCamino - 1) << "\n";

    delete[] camino;
    return true;
}

bool esRutaSeguraDFSRec(Vertice* actual, Vertice* destino, Visitados& visitados) {
    if (actual == nullptr || destino == nullptr) return false;
    if (actual->dato.zonaRoja) return false;
    if (actual == destino) return true;

    visitados.marcarVisitado(actual);
    Arista* ar = actual->adyacentes;
    while (ar != nullptr) {
        if (!visitados.estaVisitado(ar->destino) && !ar->destino->dato.zonaRoja) {
            if (esRutaSeguraDFSRec(ar->destino, destino, visitados)) return true;
        }
        ar = ar->siguiente;
    }
    return false;
}

bool esRutaSeguraDFS(Grafo& grafo, const string& origenLabel, const string& destinoLabel) {
    Vertice* origen = grafo.buscarVertice(origenLabel);
    Vertice* destino = grafo.buscarVertice(destinoLabel);

    cout << "\n===== esRutaSeguraDFS =====\n";

    if (origen == nullptr || destino == nullptr) {
        cout << "Origen o destino no existen en el grafo.\n";
        return false;
    }

    if (origen->dato.zonaRoja || destino->dato.zonaRoja) {
        cout << "Ruta invalida: el origen o el destino estan en Zona Roja.\n";
        return false;
    }

    Visitados visitados;
    bool existe = esRutaSeguraDFSRec(origen, destino, visitados);

    if (existe) {
        cout << "Si existe una ruta segura evitando todas las Zonas Rojas.\n";
    }
    else {
        cout << "No existe una ruta segura evitando todas las Zonas Rojas.\n";
    }
    return existe;
}

bool obtenerCaminoSeguroDFSRec(
    Vertice* actual,
    Vertice* destino,
    Visitados& visitados,
    std::string* caminoTemp,
    int& tamActual
) {
    if (actual == nullptr) return false;
    if (actual->dato.zonaRoja) return false;

    visitados.marcarVisitado(actual);
    caminoTemp[tamActual++] = actual->dato.label;

    if (actual == destino) {
        return true;
    }

    Arista* ar = actual->adyacentes;
    while (ar != nullptr) {
        if (!visitados.estaVisitado(ar->destino) && !ar->destino->dato.zonaRoja) {
            if (obtenerCaminoSeguroDFSRec(ar->destino, destino, visitados, caminoTemp, tamActual)) {
                return true;
            }
        }
        ar = ar->siguiente;
    }

    tamActual--;
    return false;
}

bool obtenerCaminoSeguroDFS(
    Grafo& grafo,
    const std::string& origenLabel,
    const std::string& destinoLabel,
    std::string*& camino,
    int& tamCamino
) {
    camino = nullptr;
    tamCamino = 0;

    Vertice* origen = grafo.buscarVertice(origenLabel);
    Vertice* destino = grafo.buscarVertice(destinoLabel);

    if (origen == nullptr || destino == nullptr) {
        return false;
    }

    if (origen->dato.zonaRoja || destino->dato.zonaRoja) {
        return false;
    }

    int capacidad = grafo.contarVertices();
    if (capacidad <= 0) return false;

    std::string* caminoTemp = new std::string[capacidad];
    int tamActual = 0;
    Visitados visitados;

    bool encontrado = obtenerCaminoSeguroDFSRec(
        origen,
        destino,
        visitados,
        caminoTemp,
        tamActual
    );

    if (!encontrado) {
        delete[] caminoTemp;
        return false;
    }

    camino = new std::string[tamActual];
    for (int i = 0; i < tamActual; i++) {
        camino[i] = caminoTemp[i];
    }
    tamCamino = tamActual;

    delete[] caminoTemp;
    return true;
}
