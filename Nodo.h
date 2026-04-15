#pragma once

class Vertice;

class Nodo {
public:
    Vertice* dato;
    Nodo* siguiente;

    Nodo(Vertice* v = nullptr);
};
