#pragma once
#include "Nodo.h"

class Pila {
private:
    Nodo* tope;

public:
    Pila();
    ~Pila();

    bool estaVacia() const;
    void apilar(Vertice* v);
    Vertice* desapilar();
};
