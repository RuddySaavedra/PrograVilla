#include "Dato.h"

Dato::Dato() : label(""), zonaRoja(false) {}
Dato::Dato(const std::string& etiqueta, bool roja) : label(etiqueta), zonaRoja(roja) {}
