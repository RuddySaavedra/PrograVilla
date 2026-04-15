#pragma once
#include "Nodo.h"

class Cola {
private:
    Nodo* frente;
    Nodo* fin;

public:
    Cola();
    ~Cola();

    bool estaVacia() const;
    void encolar(Vertice* v);
    Vertice* desencolar();
};
