#include "Cola.h"

Cola::Cola() : frente(nullptr), fin(nullptr) {}

Cola::~Cola() {
    while (!estaVacia()) desencolar();
}

bool Cola::estaVacia() const {
    return frente == nullptr;
}

void Cola::encolar(Vertice* v) {
    Nodo* nuevo = new Nodo(v);
    if (estaVacia()) {
        frente = fin = nuevo;
    }
    else {
        fin->siguiente = nuevo;
        fin = nuevo;
    }
}

Vertice* Cola::desencolar() {
    if (estaVacia())
        return nullptr;
    Nodo* temp = frente;
    Vertice* valor = temp->dato;
    frente = frente->siguiente;
    if (frente == nullptr)
        fin = nullptr;
    delete temp;
    return valor;
}
