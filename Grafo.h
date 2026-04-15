#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include "Vertice.h"
#include "Arista.h"
#include "Cola.h"
#include "Pila.h"
#include "Visitados.h"

class Grafo {
private:
    Vertice* vertices;
    bool dirigido;
    bool ponderado;

    int obtenerIndiceDeVertice(Vertice* objetivo, Vertice** arreglo, int n) const;
    void dfsRecursivo(Vertice* actual, Visitados& visitados) const;
    void dfsComponenteDebil(Vertice* actual, Visitados& visitados) const;
    bool existeRutaDFSRec(Vertice* actual, Vertice* destino, Visitados& visitados) const;
    bool insertarAristaInterna(Vertice* origen, Vertice* destino, int peso);

public:
    Grafo(bool esDirigido = false, bool esPonderado = true);
    ~Grafo();

    void configurar(bool esDirigido, bool esPonderado);
    bool esDirigido() const;
    bool esPonderado() const;

    void limpiar();
    int contarVertices() const;
    Vertice* obtenerPrimerVertice() const;
    Vertice* buscarVertice(const std::string& label) const;

    bool insertarVertice(const Dato& d);
    bool existeArista(Vertice* origen, Vertice* destino) const;
    
    bool insertarArista(Vertice* origen, Vertice* destino, int peso = 1);
    bool insertarArista(const std::string& origenLabel, const std::string& destinoLabel, int peso = 1);

    void mostrarInformacionGeneral() const;
    void imprimirListaAdyacencia() const;
    void imprimirAdyacenciaDeVertice(const std::string& label) const;

    void obtenerArregloVertices(Vertice**& arreglo, int& n) const;
    int** construirMatrizAdyacencia(std::string*& etiquetas, int& n) const;
    void liberarMatriz(int** matriz, int n) const;
    void imprimirMapeoIndices(const std::string* etiquetas, int n) const;
    void imprimirMatrizAdyacencia() const;

    void BFS(Vertice* inicio) const;
    void BFS(const std::string& inicioLabel) const;
    
    void DFS(Vertice* inicio) const;
    void DFS(const std::string& inicioLabel) const;
    
    bool obtenerCaminoBFS(Vertice* origen, Vertice* destino, std::string*& camino, int& tamCamino) const;
    bool obtenerCaminoBFS(const std::string& origenLabel, const std::string& destinoLabel, std::string*& camino, int& tamCamino) const;
    
    bool existeRutaDFS(Vertice* origen, Vertice* destino) const;
    bool existeRutaDFS(const std::string& origenLabel, const std::string& destinoLabel) const;

    void componentesConexas() const;

    bool dijkstra(Vertice* origen, Vertice* destino, std::string*& camino, int& tamCamino, int& costoTotal) const;
    bool dijkstra(const std::string& origenLabel, const std::string& destinoLabel, std::string*& camino, int& tamCamino, int& costoTotal) const;
    
    int** warshall(std::string*& etiquetas, int& n) const;
    void imprimirWarshall() const;
    int** floydWarshall(std::string*& etiquetas, int& n) const;
    void imprimirFloydWarshall() const;

    bool guardarEnArchivo(const std::string& nombreArchivo) const;
    bool cargarDesdeArchivo(const std::string& nombreArchivo);
};
