#pragma once
#include "Dato.h"

class Arista;

class Vertice {
public:
    Dato dato;
    Arista* adyacentes;
    Vertice* siguiente;

    Vertice(const Dato& d);
};
