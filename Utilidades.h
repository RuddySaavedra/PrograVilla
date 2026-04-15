#pragma once
#include <string>

extern const int INF;

std::string trim(const std::string& s);
std::string toLowerSimple(std::string s);
bool textoASiNo(const std::string& s);
std::string boolASiNo(bool valor);
bool partirTresCampos(const std::string& linea, char separador, std::string& a, std::string& b, std::string& c);
bool partirDosCampos(const std::string& linea, char separador, std::string& a, std::string& b);
int stringAEntero(const std::string& s);
