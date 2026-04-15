#pragma once
#include <string>

class Dato {
public:
    std::string label;
    bool zonaRoja;

    Dato();
    Dato(const std::string& etiqueta, bool roja);
};
