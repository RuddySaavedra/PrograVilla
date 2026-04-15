#pragma once
#include "Grafo.h"

void pausarConEnter();
void mostrarMenuPrincipal();
void mostrarMenuBasicas();
void mostrarMenuRecorridos();
void mostrarMenuAvanzados();
void crearGrafoManual(Grafo& grafo);
void submenuBasicas(Grafo& grafo);
void submenuRecorridos(Grafo& grafo);
void submenuAvanzados(Grafo& grafo);
void crearArchivoEjemploSiNoExiste();

