#pragma once

class Vertice;

class Arista {
public:
    Vertice* destino;
    int peso;
    Arista* siguiente;

    Arista(Vertice* d = nullptr, int p = 1);
};
