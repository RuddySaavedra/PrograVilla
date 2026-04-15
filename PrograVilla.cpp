// PrograVilla.cpp : Este archivo contiene la función "main". La ejecución del programa comienza y termina ahí.
//

#include <iostream>
#include <string>
#include "Grafo.h"
#include "Menu.h"
#include "Utilidades.h"

using namespace std;

int main() {
    Grafo grafo(false, true);
    crearArchivoEjemploSiNoExiste();

    int opcion = -1;
    string nombreArchivo;

    cout << "========================================================\n";
    cout << "   Recorriendo Progra-Villa y preparandonos para escapar\n";
    cout << "   Ruddy Saavedra Gamarra\n";
    cout << "========================================================\n";
    cout << "Se genero automaticamente un archivo de ejemplo: progra_villa_ejemplo.txt\n";

    while (opcion != 0) {
        mostrarMenuPrincipal();
        cin >> opcion;
        cin.ignore(10000, '\n');

        switch (opcion) {
        case 1:
            cout << "Nombre del archivo a cargar: ";
            getline(cin, nombreArchivo);
            if (grafo.cargarDesdeArchivo(trim(nombreArchivo))) {
                cout << "Grafo cargado correctamente desde archivo.\n";
            }
            else {
                cout << "No se pudo cargar el archivo o esta vacio. Puede construir el grafo manualmente.\n";
            }
            break;
        case 2:
            crearGrafoManual(grafo);
            break;
        case 3:
            grafo.mostrarInformacionGeneral();
            grafo.imprimirListaAdyacencia();
            break;
        case 4:
            submenuBasicas(grafo);
            break;
        case 5:
            submenuRecorridos(grafo);
            break;
        case 6:
            submenuAvanzados(grafo);
            break;
        case 7:
            cout << "Nombre del archivo donde desea guardar: ";
            getline(cin, nombreArchivo);
            if (grafo.guardarEnArchivo(trim(nombreArchivo))) {
                cout << "Grafo guardado correctamente.\n";
            }
            else {
                cout << "No se pudo guardar el archivo.\n";
            }
            break;
        case 0:
            cout << "Saliendo del programa...\n";
            break;
        default:
            cout << "Opcion invalida.\n";
        }
    }

    return 0;
}


// Ejecutar programa: Ctrl + F5 o menú Depurar > Iniciar sin depurar
// Depurar programa: F5 o menú Depurar > Iniciar depuración

// Sugerencias para primeros pasos: 1. Use la ventana del Explorador de soluciones para agregar y administrar archivos
//   2. Use la ventana de Team Explorer para conectar con el control de código fuente
//   3. Use la ventana de salida para ver la salida de compilación y otros mensajes
//   4. Use la ventana Lista de errores para ver los errores
//   5. Vaya a Proyecto > Agregar nuevo elemento para crear nuevos archivos de código, o a Proyecto > Agregar elemento existente para agregar archivos de código existentes al proyecto
//   6. En el futuro, para volver a abrir este proyecto, vaya a Archivo > Abrir > Proyecto y seleccione el archivo .sln
