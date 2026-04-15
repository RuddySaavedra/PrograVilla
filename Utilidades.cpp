#include "Utilidades.h"

const int INF = 1000000000;

std::string trim(const std::string& s) {
    int inicio = 0;
    int fin = (int)s.length() - 1;

    while (inicio <= fin && (s[inicio] == ' ' || s[inicio] == '\t' || s[inicio] == '\r' || s[inicio] == '\n')) {
        inicio++;
    }
    while (fin >= inicio && (s[fin] == ' ' || s[fin] == '\t' || s[fin] == '\r' || s[fin] == '\n')) {
        fin--;
    }

    if (inicio > fin)
        return "";
    return s.substr(inicio, fin - inicio + 1);
}

std::string toLowerSimple(std::string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = char(s[i] - 'A' + 'a');
        }
    }
    return s;
}

bool textoASiNo(const std::string& s) {
    std::string t = toLowerSimple(trim(s));
    return (t == "si" || t == "sí" || t == "true" || t == "1");
}

std::string boolASiNo(bool valor) {
    return valor ? "Si" : "No";
}

bool partirTresCampos(const std::string& linea, char separador, std::string& a, std::string& b, std::string& c) {
    size_t p1 = linea.find(separador);
    if (p1 == std::string::npos)
        return false;
    size_t p2 = linea.find(separador, p1 + 1);
    if (p2 == std::string::npos)
        return false;
    a = trim(linea.substr(0, p1));
    b = trim(linea.substr(p1 + 1, p2 - p1 - 1));
    c = trim(linea.substr(p2 + 1));
    return true;
}

bool partirDosCampos(const std::string& linea, char separador, std::string& a, std::string& b) {
    size_t p = linea.find(separador);
    if (p == std::string::npos) return false;
    a = trim(linea.substr(0, p));
    b = trim(linea.substr(p + 1));
    return true;
}

int stringAEntero(const std::string& s) {
    bool negativo = false;
    int i = 0;
    std::string t = trim(s);
    if (t.length() == 0) 
        return 0;
    if (t[0] == '-') {
        negativo = true;
        i = 1;
    }
    int valor = 0;
    for (; i < (int)t.length(); i++) {
        if (t[i] < '0' || t[i] > '9')
            break;
        valor = valor * 10 + (t[i] - '0');
    }
    return negativo ? -valor : valor;
}
