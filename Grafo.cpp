#include "Grafo.h"
#include "Utilidades.h"

using namespace std;

Grafo::Grafo(bool esDirigido, bool esPonderado)
    : vertices(nullptr), dirigido(esDirigido), ponderado(esPonderado) {
}

Grafo::~Grafo() {
    limpiar();
}

void Grafo::configurar(bool esDirigido, bool esPonderado) {
    dirigido = esDirigido;
    ponderado = esPonderado;
}

bool Grafo::esDirigido() const { return dirigido; }
bool Grafo::esPonderado() const { return ponderado; }

void Grafo::limpiar() {
    Vertice* actualV = vertices;
    while (actualV != nullptr) {
        Arista* actualA = actualV->adyacentes;
        while (actualA != nullptr) {
            Arista* tempA = actualA;
            actualA = actualA->siguiente;
            delete tempA;
        }
        Vertice* tempV = actualV;
        actualV = actualV->siguiente;
        delete tempV;
    }
    vertices = nullptr;
}

int Grafo::contarVertices() const {
    int c = 0;
    Vertice* actual = vertices;
    while (actual != nullptr) {
        c++;
        actual = actual->siguiente;
    }
    return c;
}

Vertice* Grafo::obtenerPrimerVertice() const {
    return vertices;
}

Vertice* Grafo::buscarVertice(const string& label) const {
    Vertice* actual = vertices;
    while (actual != nullptr) {
        if (actual->dato.label == label)
            return actual;
        actual = actual->siguiente;
    }
    return nullptr;
}

bool Grafo::insertarVertice(const Dato& d) {
    if (buscarVertice(d.label) != nullptr)
        return false;

    Vertice* nuevo = new Vertice(d);
    if (vertices == nullptr) {
        vertices = nuevo;
    }
    else {
        Vertice* actual = vertices;
        while (actual->siguiente != nullptr)
            actual = actual->siguiente;
        actual->siguiente = nuevo;
    }
    return true;
}

bool Grafo::existeArista(Vertice* origen, Vertice* destino) const {
    if (origen == nullptr || destino == nullptr)
        return false;
    Arista* actual = origen->adyacentes;
    while (actual != nullptr) {
        if (actual->destino == destino)
            return true;
        actual = actual->siguiente;
    }
    return false;
}

bool Grafo::insertarAristaInterna(Vertice* origen, Vertice* destino, int peso) {
    if (origen == nullptr || destino == nullptr)
        return false;
    if (existeArista(origen, destino))
        return false;

    Arista* nueva = new Arista(destino, ponderado ? peso : 1);
    if (origen->adyacentes == nullptr) {
        origen->adyacentes = nueva;
    }
    else {
        Arista* actual = origen->adyacentes;
        while (actual->siguiente != nullptr)
            actual = actual->siguiente;
        actual->siguiente = nueva;
    }
    return true;
}

bool Grafo::insertarArista(Vertice* origen, Vertice* destino, int peso) {
    if (origen == nullptr || destino == nullptr)
        return false;

    if (peso < 0 && ponderado) {
        cout << "No se permiten pesos negativos para Dijkstra/Floyd en este programa.\n";
        return false;
    }

    bool ok = insertarAristaInterna(origen, destino, peso);
    if (!ok)
        return false;

    if (!dirigido && origen != destino) {
        insertarAristaInterna(destino, origen, peso);
    }
    return true;
}
bool Grafo::insertarArista(const string& origenLabel, const string& destinoLabel, int peso) {
    Vertice* origen = buscarVertice(origenLabel);
    Vertice* destino = buscarVertice(destinoLabel);
    return insertarArista(origen, destino, peso);
}

void Grafo::mostrarInformacionGeneral() const {
    cout << "Dirigido: " << boolASiNo(dirigido) << "\n";
    cout << "Ponderado: " << boolASiNo(ponderado) << "\n";
    cout << "Cantidad de vertices: " << contarVertices() << "\n";
}

void Grafo::imprimirListaAdyacencia() const {
    if (vertices == nullptr) {
        cout << "El grafo esta vacio.\n";
        return;
    }

    cout << "\n===== LISTA DE ADYACENCIA =====\n";
    Vertice* actual = vertices;
    while (actual != nullptr) {
        cout << actual->dato.label << "[zonaRoja=" << (actual->dato.zonaRoja ? "true" : "false") << "] | ";
        Arista* ar = actual->adyacentes;
        if (ar == nullptr) {
            cout << "(sin conexiones)";
        }
        while (ar != nullptr) {
            cout << ar->destino->dato.label;
            if (ponderado)
                cout << "(" << ar->peso << ")";
            if (ar->siguiente != nullptr)
                cout << ", ";
            ar = ar->siguiente;
        }
        cout << "\n";
        actual = actual->siguiente;
    }
}

void Grafo::imprimirAdyacenciaDeVertice(const string& label) const {
    Vertice* v = buscarVertice(label);
    if (v == nullptr) {
        cout << "Vertice no encontrado.\n";
        return;
    }

    cout << v->dato.label << "[zonaRoja=" << (v->dato.zonaRoja ? "true" : "false") << "] | ";
    Arista* ar = v->adyacentes;
    if (ar == nullptr) cout << "(sin conexiones)";
    while (ar != nullptr) {
        cout << ar->destino->dato.label;
        if (ponderado) cout << "(" << ar->peso << ")";
        if (ar->siguiente != nullptr) cout << ", ";
        ar = ar->siguiente;
    }
    cout << "\n";
}

int Grafo::obtenerIndiceDeVertice(Vertice* objetivo, Vertice** arreglo, int n) const {
    for (int i = 0; i < n; i++) {
        if (arreglo[i] == objetivo) return i;
    }
    return -1;
}

void Grafo::obtenerArregloVertices(Vertice**& arreglo, int& n) const {
    n = contarVertices();
    arreglo = nullptr;
    if (n <= 0) return;

    arreglo = new Vertice * [n];
    Vertice* actual = vertices;
    int i = 0;
    while (actual != nullptr && i < n) {
        arreglo[i++] = actual;
        actual = actual->siguiente;
    }
}

int** Grafo::construirMatrizAdyacencia(string*& etiquetas, int& n) const {
    Vertice** arregloVertices = nullptr;
    obtenerArregloVertices(arregloVertices, n);
    etiquetas = nullptr;
    if (n == 0) return nullptr;

    etiquetas = new string[n];
    for (int i = 0; i < n; i++)
        etiquetas[i] = arregloVertices[i]->dato.label;

    int** matriz = new int* [n];
    for (int i = 0; i < n; i++) {
        matriz[i] = new int[n];
        for (int j = 0; j < n; j++) matriz[i][j] = 0;
    }

    for (int i = 0; i < n; i++) {
        Arista* ar = arregloVertices[i]->adyacentes;
        while (ar != nullptr) {
            int j = obtenerIndiceDeVertice(ar->destino, arregloVertices, n);
            if (j != -1)
                matriz[i][j] = ponderado ? ar->peso : 1;
            ar = ar->siguiente;
        }
    }

    delete[] arregloVertices;
    return matriz;
}

void Grafo::liberarMatriz(int** matriz, int n) const {
    if (matriz == nullptr)
        return;
    for (int i = 0; i < n; i++)
        delete[] matriz[i];
    delete[] matriz;
}

void Grafo::imprimirMapeoIndices(const string* etiquetas, int n) const {
    cout << "\nMapeo indice -> vertice:\n";
    for (int i = 0; i < n; i++) {
        cout << "  " << i << " -> " << etiquetas[i] << "\n";
    }
}

void Grafo::imprimirMatrizAdyacencia() const {
    int n = 0;
    string* etiquetas = nullptr;
    int** matriz = construirMatrizAdyacencia(etiquetas, n);

    if (matriz == nullptr) {
        cout << "El grafo esta vacio.\n";
        return;
    }

    cout << "\n===== MATRIZ DE ADYACENCIA =====\n";
    cout << "0 = no hay arista. Si el grafo es ponderado, el valor es el peso.\n\n";

    cout << "\t";
    for (int j = 0; j < n; j++) {
        cout << j << "\t";
    }
    cout << "\n";

    for (int i = 0; i < n; i++) {
        cout << i << "\t";
        for (int j = 0; j < n; j++) {
            cout << matriz[i][j] << "\t";
        }
        cout << "\n";
    }

    imprimirMapeoIndices(etiquetas, n);

    delete[] etiquetas;
    liberarMatriz(matriz, n);
}

void Grafo::BFS(Vertice* inicio) const {
    if (inicio == nullptr) {
        cout << "Vertice inicial no encontrado.\n";
        return;
    }

    Visitados visitados;
    Cola cola;

    visitados.marcarVisitado(inicio);
    cola.encolar(inicio);

    cout << "Recorrido BFS: ";
    while (!cola.estaVacia()) {
        Vertice* actual = cola.desencolar();
        cout << actual->dato.label << " ";

        Arista* ar = actual->adyacentes;
        while (ar != nullptr) {
            if (!visitados.estaVisitado(ar->destino)) {
                visitados.marcarVisitado(ar->destino);
                cola.encolar(ar->destino);
            }
            ar = ar->siguiente;
        }
    }
    cout << "\n";
}

void Grafo::BFS(const string& inicioLabel) const {
    Vertice* inicio = buscarVertice(inicioLabel);
    BFS(inicio);
}

void Grafo::DFS(Vertice* inicio) const {
    if (inicio == nullptr) {
        cout << "Vertice inicial no encontrado.\n";
        return;
    }

    Visitados visitados;
    Pila pila;
    pila.apilar(inicio);

    cout << "Recorrido DFS: ";
    while (!pila.estaVacia()) {
        Vertice* actual = pila.desapilar();
        if (visitados.estaVisitado(actual)) continue;

        visitados.marcarVisitado(actual);
        cout << actual->dato.label << " ";

        Arista* ar = actual->adyacentes;
        while (ar != nullptr) {
            if (!visitados.estaVisitado(ar->destino)) {
                pila.apilar(ar->destino);
            }
            ar = ar->siguiente;
        }
    }
    cout << "\n";
}

void Grafo::DFS(const string& inicioLabel) const {
    Vertice* inicio = buscarVertice(inicioLabel);
    DFS(inicio);
}

bool Grafo::obtenerCaminoBFS(Vertice* origen, Vertice* destino, string*& camino, int& tamCamino) const {
    camino = nullptr;
    tamCamino = 0;

    if (origen == nullptr || destino == nullptr)
        return false;

    Vertice** arreglo = nullptr;
    int n = 0;
    obtenerArregloVertices(arreglo, n);
    if (n == 0) return false;

    bool* visitado = new bool[n];
    int* padre = new int[n];
    for (int i = 0; i < n; i++) {
        visitado[i] = false;
        padre[i] = -1;
    }

    Cola cola;
    int idxOrigen = obtenerIndiceDeVertice(origen, arreglo, n);
    int idxDestino = obtenerIndiceDeVertice(destino, arreglo, n);

    visitado[idxOrigen] = true;
    cola.encolar(origen);

    bool encontrado = false;
    while (!cola.estaVacia()) {
        Vertice* actual = cola.desencolar();
        int idxActual = obtenerIndiceDeVertice(actual, arreglo, n);

        if (actual == destino) {
            encontrado = true;
            break;
        }

        Arista* ar = actual->adyacentes;
        while (ar != nullptr) {
            int idxVecino = obtenerIndiceDeVertice(ar->destino, arreglo, n);
            if (!visitado[idxVecino]) {
                visitado[idxVecino] = true;
                padre[idxVecino] = idxActual;
                cola.encolar(ar->destino);
            }
            ar = ar->siguiente;
        }
    }

    if (encontrado || origen == destino) {
        int longitud = 0;
        int actual = idxDestino;
        while (actual != -1) {
            longitud++;
            actual = padre[actual];
        }

        camino = new string[longitud];
        tamCamino = longitud;
        actual = idxDestino;
        for (int i = longitud - 1; i >= 0; i--) {
            camino[i] = arreglo[actual]->dato.label;
            actual = padre[actual];
        }
    }

    delete[] visitado;
    delete[] padre;
    delete[] arreglo;
    return (encontrado || origen == destino);
}

bool Grafo::obtenerCaminoBFS(const string& origenLabel, const string& destinoLabel, string*& camino, int& tamCamino) const {
    Vertice* origen = buscarVertice(origenLabel);
    Vertice* destino = buscarVertice(destinoLabel);
    return obtenerCaminoBFS(origen, destino, camino, tamCamino);
}

bool Grafo::existeRutaDFSRec(Vertice* actual, Vertice* destino, Visitados& visitados) const {
    if (actual == nullptr)
        return false;
    if (actual == destino)
        return true;

    visitados.marcarVisitado(actual);
    Arista* ar = actual->adyacentes;
    while (ar != nullptr) {
        if (!visitados.estaVisitado(ar->destino)) {
            if (existeRutaDFSRec(ar->destino, destino, visitados))
                return true;
        }
        ar = ar->siguiente;
    }
    return false;
}

bool Grafo::existeRutaDFS(Vertice* origen, Vertice* destino) const {
    if (origen == nullptr || destino == nullptr)
        return false;

    Visitados visitados;
    return existeRutaDFSRec(origen, destino, visitados);
}

bool Grafo::existeRutaDFS(const string& origenLabel, const string& destinoLabel) const {
    Vertice* origen = buscarVertice(origenLabel);
    Vertice* destino = buscarVertice(destinoLabel);
    return existeRutaDFS(origen, destino);
}

void Grafo::dfsRecursivo(Vertice* actual, Visitados& visitados) const {
    if (actual == nullptr || visitados.estaVisitado(actual))
        return;
    visitados.marcarVisitado(actual);
    cout << actual->dato.label << " ";

    Arista* ar = actual->adyacentes;
    while (ar != nullptr) {
        if (!visitados.estaVisitado(ar->destino)) {
            dfsRecursivo(ar->destino, visitados);
        }
        ar = ar->siguiente;
    }
}

void Grafo::dfsComponenteDebil(Vertice* actual, Visitados& visitados) const {
    if (actual == nullptr || visitados.estaVisitado(actual))
        return;
    visitados.marcarVisitado(actual);
    cout << actual->dato.label << " ";

    Arista* ar = actual->adyacentes;
    while (ar != nullptr) {
        if (!visitados.estaVisitado(ar->destino)) {
            dfsComponenteDebil(ar->destino, visitados);
        }
        ar = ar->siguiente;
    }

    Vertice* v = vertices;
    while (v != nullptr) {
        Arista* a2 = v->adyacentes;
        while (a2 != nullptr) {
            if (a2->destino == actual && !visitados.estaVisitado(v)) {
                dfsComponenteDebil(v, visitados);
            }
            a2 = a2->siguiente;
        }
        v = v->siguiente;
    }
}

void Grafo::componentesConexas() const {
    if (vertices == nullptr) {
        cout << "El grafo esta vacio.\n";
        return;
    }

    Visitados visitados;
    int componente = 0;
    Vertice* actual = vertices;

    cout << "\n===== COMPONENTES CONEXAS =====\n";
    if (dirigido) {
        cout << "Para grafo dirigido se usa conectividad debil (weak connectivity).\n";
    }
    else {
        cout << "Para grafo no dirigido se usa conectividad estandar.\n";
    }

    while (actual != nullptr) {
        if (!visitados.estaVisitado(actual)) {
            componente++;
            cout << "Componente " << componente << ": ";
            if (dirigido) {
                dfsComponenteDebil(actual, visitados);
            }
            else {
                dfsRecursivo(actual, visitados);
            }
            cout << "\n";
        }
        actual = actual->siguiente;
    }

    if (componente == 1) {
        cout << "Resultado: todo el mapa esta conectado.\n";
    }
    else {
        cout << "Resultado: hay " << componente << " componentes, existen zonas aisladas.\n";
    }
}

bool Grafo::dijkstra(Vertice* origen, Vertice* destino, string*& camino, int& tamCamino, int& costoTotal) const {
    camino = nullptr;
    tamCamino = 0;
    costoTotal = INF;

    if (origen == nullptr || destino == nullptr)
        return false;

    Vertice** arreglo = nullptr;
    int n = 0;
    obtenerArregloVertices(arreglo, n);
    if (n == 0) return false;

    int* dist = new int[n];
    int* padre = new int[n];
    bool* usado = new bool[n];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        padre[i] = -1;
        usado[i] = false;
    }

    int idxOrigen = obtenerIndiceDeVertice(origen, arreglo, n);
    int idxDestino = obtenerIndiceDeVertice(destino, arreglo, n);
    dist[idxOrigen] = 0;

    for (int iter = 0; iter < n; iter++) {
        int mejor = -1;
        for (int i = 0; i < n; i++) {
            if (!usado[i] && (mejor == -1 || dist[i] < dist[mejor])) {
                mejor = i;
            }
        }
        if (mejor == -1 || dist[mejor] == INF) break;

        usado[mejor] = true;
        Arista* ar = arreglo[mejor]->adyacentes;
        while (ar != nullptr) {
            int j = obtenerIndiceDeVertice(ar->destino, arreglo, n);
            int peso = ponderado ? ar->peso : 1;
            if (!usado[j] && dist[mejor] + peso < dist[j]) {
                dist[j] = dist[mejor] + peso;
                padre[j] = mejor;
            }
            ar = ar->siguiente;
        }
    }

    bool existe = dist[idxDestino] != INF;
    if (existe) {
        costoTotal = dist[idxDestino];
        int longitud = 0;
        int actual = idxDestino;
        while (actual != -1) {
            longitud++;
            actual = padre[actual];
        }

        tamCamino = longitud;
        camino = new string[longitud];
        actual = idxDestino;
        for (int i = longitud - 1; i >= 0; i--) {
            camino[i] = arreglo[actual]->dato.label;
            actual = padre[actual];
        }
    }

    delete[] dist;
    delete[] padre;
    delete[] usado;
    delete[] arreglo;
    return existe;
}

bool Grafo::dijkstra(const string& origenLabel, const string& destinoLabel, string*& camino, int& tamCamino, int& costoTotal) const {
    Vertice* origen = buscarVertice(origenLabel);
    Vertice* destino = buscarVertice(destinoLabel);
    return dijkstra(origen, destino, camino, tamCamino, costoTotal);
}

int** Grafo::warshall(string*& etiquetas, int& n) const {
    int** matriz = construirMatrizAdyacencia(etiquetas, n);
    if (matriz == nullptr)
        return nullptr;

    int** cierre = new int* [n];
    for (int i = 0; i < n; i++) {
        cierre[i] = new int[n];
        for (int j = 0; j < n; j++) {
            cierre[i][j] = (matriz[i][j] != 0) ? 1 : 0;
        }
        cierre[i][i] = 1;
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cierre[i][j] = cierre[i][j] || (cierre[i][k] && cierre[k][j]);
            }
        }
    }

    liberarMatriz(matriz, n);
    return cierre;
}

void Grafo::imprimirWarshall() const {
    int n = 0;
    string* etiquetas = nullptr;
    int** cierre = warshall(etiquetas, n);
    if (cierre == nullptr) {
        cout << "El grafo esta vacio.\n";
        return;
    }

    cout << "\n===== WARSHALL (CIERRE TRANSITIVO) =====\n";
    cout << "1 = existe camino, 0 = no existe camino.\n\n";
    cout << "\t";
    for (int j = 0; j < n; j++)
        cout << j << "\t";
    cout << "\n";

    for (int i = 0; i < n; i++) {
        cout << i << "\t";
        for (int j = 0; j < n; j++) cout << cierre[i][j] << "\t";
        cout << "\n";
    }

    imprimirMapeoIndices(etiquetas, n);
    delete[] etiquetas;
    liberarMatriz(cierre, n);
}

int** Grafo::floydWarshall(string*& etiquetas, int& n) const {
    int** matriz = construirMatrizAdyacencia(etiquetas, n);
    if (matriz == nullptr)
        return nullptr;

    int** dist = new int* [n];
    for (int i = 0; i < n; i++) {
        dist[i] = new int[n];
        for (int j = 0; j < n; j++) {
            if (i == j) dist[i][j] = 0;
            else if (matriz[i][j] != 0) dist[i][j] = matriz[i][j];
            else dist[i][j] = INF;
        }
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] < INF && dist[k][j] < INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    liberarMatriz(matriz, n);
    return dist;
}

void Grafo::imprimirFloydWarshall() const {
    int n = 0;
    string* etiquetas = nullptr;
    int** dist = floydWarshall(etiquetas, n);
    if (dist == nullptr) {
        cout << "El grafo esta vacio.\n";
        return;
    }

    cout << "\n===== FLOYD-WARSHALL =====\n";
    cout << "Menor costo entre todos los pares de vertices. INF = no alcanzable.\n\n";
    cout << "\t";
    for (int j = 0; j < n; j++)
        cout << j << "\t";
    cout << "\n";

    for (int i = 0; i < n; i++) {
        cout << i << "\t";
        for (int j = 0; j < n; j++) {
            if (dist[i][j] >= INF / 2)
                cout << "INF\t";
            else
                cout << dist[i][j] << "\t";
        }
        cout << "\n";
    }

    imprimirMapeoIndices(etiquetas, n);
    delete[] etiquetas;
    liberarMatriz(dist, n);
}

bool Grafo::guardarEnArchivo(const string& nombreArchivo) const {
    ofstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open()) return false;

    archivo << "Dirigido: " << boolASiNo(dirigido) << "\n";
    archivo << "Ponderado: " << boolASiNo(ponderado) << "\n";
    archivo << "Vertices:\n";

    Vertice* v = vertices;
    while (v != nullptr) {
        archivo << v->dato.label << "|" << (v->dato.zonaRoja ? "true" : "false") << "\n";
        v = v->siguiente;
    }

    archivo << "Aristas:\n";
    v = vertices;
    while (v != nullptr) {
        Arista* a = v->adyacentes;
        while (a != nullptr) {
            bool escribir = true;
            if (!dirigido && v != a->destino) {
                if (v->dato.label > a->destino->dato.label) {
                    escribir = false;
                }
            }
            if (escribir) {
                archivo << v->dato.label << "|" << a->destino->dato.label << "|" << (ponderado ? a->peso : 1) << "\n";
            }
            a = a->siguiente;
        }
        v = v->siguiente;
    }

    archivo.close();
    return true;
}

bool Grafo::cargarDesdeArchivo(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo.c_str());
    if (!archivo.is_open())
        return false;

    string linea;
    if (!getline(archivo, linea)) {
        archivo.close();
        return false;
    }
    if (trim(linea) == "") {
        archivo.close();
        return false;
    }

    limpiar();

    string valor;
    size_t pos = linea.find(":");
    if (pos == string::npos)
        return false;
    valor = trim(linea.substr(pos + 1));
    dirigido = textoASiNo(valor);

    if (!getline(archivo, linea))
        return false;
    pos = linea.find(":");
    if (pos == string::npos)
        return false;
    valor = trim(linea.substr(pos + 1));
    ponderado = textoASiNo(valor);

    if (!getline(archivo, linea))
        return false;
    if (trim(linea) != "Vertices:")
        return false;

    while (getline(archivo, linea)) {
        linea = trim(linea);
        if (linea == "")
            continue;
        if (linea == "Aristas:")
            break;

        string label, zr;
        if (partirDosCampos(linea, '|', label, zr)) {
            insertarVertice(Dato(label, textoASiNo(zr)));
        }
    }

    while (getline(archivo, linea)) {
        linea = trim(linea);
        if (linea == "")
            continue;
        string o, d, p;
        if (partirTresCampos(linea, '|', o, d, p)) {
            insertarArista(o, d, stringAEntero(p));
        }
    }

    archivo.close();
    return true;
}
