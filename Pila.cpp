#include "Pila.h"

Pila::Pila() : tope(nullptr) {}

Pila::~Pila() {
    while (!estaVacia()) desapilar();
}

bool Pila::estaVacia() const {
    return tope == nullptr;
}

void Pila::apilar(Vertice* v) {
    Nodo* nuevo = new Nodo(v);
    nuevo->siguiente = tope;
    tope = nuevo;
}

Vertice* Pila::desapilar() {
    if (estaVacia())
        return nullptr;
    Nodo* temp = tope;
    Vertice* valor = temp->dato;
    tope = tope->siguiente;
    delete temp;
    return valor;
}
