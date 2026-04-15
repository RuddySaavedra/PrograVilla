#pragma once
#include "Nodo.h"

class Visitados {
private:
    Nodo* cabeza;

public:
    Visitados();
    ~Visitados();

    void limpiar();
    bool estaVisitado(Vertice* v) const;
    void marcarVisitado(Vertice* v);
};
