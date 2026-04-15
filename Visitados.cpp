#include "Visitados.h"

Visitados::Visitados() : cabeza(nullptr) {}

Visitados::~Visitados() {
    limpiar();
}

void Visitados::limpiar() {
    Nodo* actual = cabeza;
    while (actual != nullptr) {
        Nodo* temp = actual;
        actual = actual->siguiente;
        delete temp;
    }
    cabeza = nullptr;
}

bool Visitados::estaVisitado(Vertice* v) const {
    Nodo* actual = cabeza;
    while (actual != nullptr) {
        if (actual->dato == v)
            return true;
        actual = actual->siguiente;
    }
    return false;
}

void Visitados::marcarVisitado(Vertice* v) {
    if (v == nullptr || estaVisitado(v))
        return;
    Nodo* nuevo = new Nodo(v);
    nuevo->siguiente = cabeza;
    cabeza = nuevo;
}
