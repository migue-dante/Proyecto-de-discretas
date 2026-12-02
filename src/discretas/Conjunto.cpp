// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Conjunto. Responsable: Miguel (base).
#include "discretas/Conjunto.h"

Conjunto::Conjunto() {}

// ∈ : recorre los elementos hasta encontrar x (un ∃ en código).
bool Conjunto::contiene(const std::string& x) const {
    for (const std::string& e : elementos) {
        if (e == x) return true;
    }
    return false;
}

bool Conjunto::agregar(const std::string& x) {
    if (contiene(x)) return false;
    elementos.push_back(x);
    return true;
}

int Conjunto::cardinalidad() const {
    return static_cast<int>(elementos.size());
}

bool Conjunto::estaVacio() const {
    return elementos.empty();
}

// ∪ : copia this y le agrega lo de otro (agregar ya evita repetidos).
Conjunto Conjunto::unir(const Conjunto& otro) const {
    Conjunto r = *this;
    for (const std::string& e : otro.elementos) r.agregar(e);
    return r;
}

// ∩ : se queda con lo de this que también está en otro.
Conjunto Conjunto::interseccion(const Conjunto& otro) const {
    Conjunto r;
    for (const std::string& e : elementos) {
        if (otro.contiene(e)) r.agregar(e);
    }
    return r;
}

// − : se queda con lo de this que NO está en otro.
Conjunto Conjunto::diferencia(const Conjunto& otro) const {
    Conjunto r;
    for (const std::string& e : elementos) {
        if (!otro.contiene(e)) r.agregar(e);
    }
    return r;
}

// ⊆ : un ∀ en código. Devuelve false con el primer contraejemplo.
bool Conjunto::esSubconjuntoDe(const Conjunto& otro) const {
    for (const std::string& e : elementos) {
        if (!otro.contiene(e)) return false;
    }
    return true;
}

bool Conjunto::esIgualA(const Conjunto& otro) const {
    return esSubconjuntoDe(otro) && otro.esSubconjuntoDe(*this);
}

bool Conjunto::sonDisjuntos(const Conjunto& otro) const {
    return interseccion(otro).estaVacio();
}

const std::vector<std::string>& Conjunto::getElementos() const {
    return elementos;
}

std::string Conjunto::aTexto() const {
    std::string s = "{";
    for (int i = 0; i < cardinalidad(); i++) {
        if (i > 0) s += ", ";
        s += elementos[i];
    }
    return s + "}";
}
