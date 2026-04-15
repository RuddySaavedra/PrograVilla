#pragma once
#include <string>
#include "Grafo.h"

void imprimirCamino(const std::string* camino, int tamCamino);
bool buscarSuministrosBFS(Grafo& grafo, const std::string& refugioInicial, const std::string& hospital);
bool esRutaSeguraDFSRec(Vertice* actual, Vertice* destino, Visitados& visitados);
bool esRutaSeguraDFS(Grafo& grafo, const std::string& origenLabel, const std::string& destinoLabel);
bool obtenerCaminoSeguroDFS(Grafo& grafo, const std::string& origenLabel, const std::string& destinoLabel, std::string*& camino, int& tamCamino);