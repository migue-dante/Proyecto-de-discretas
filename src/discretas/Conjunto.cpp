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

// Crea el conjunto vacío ∅.
Conjunto::Conjunto() {}

// ∈ : recorre los elementos hasta encontrar x (un ∃ en código).
bool Conjunto::contiene(const std::string& x) const {
    for (const std::string& e : elementos) {
        if (e == x) return true;
    }
    return false;
}

// Agrega x solo si x ∉ A (un conjunto no tiene repetidos).
// Recibe: x. Devuelve: true si lo agregó, false si ya estaba.
bool Conjunto::agregar(const std::string& x) {
    if (contiene(x)) return false;
    elementos.push_back(x);
    return true;
}

// |A|: cuántos elementos tiene. Devuelve: el número.
int Conjunto::cardinalidad() const {
    return static_cast<int>(elementos.size());
}

// ¿A = ∅? Devuelve: true si no tiene elementos.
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

// A = B por doble contención: A ⊆ B ∧ B ⊆ A (el orden no importa).
// Recibe: B. Devuelve: true si son iguales.
bool Conjunto::esIgualA(const Conjunto& otro) const {
    return esSubconjuntoDe(otro) && otro.esSubconjuntoDe(*this);
}

// ¿A ∩ B = ∅? Recibe: B. Devuelve: true si no comparten elementos.
bool Conjunto::sonDisjuntos(const Conjunto& otro) const {
    return interseccion(otro).estaVacio();
}

// Devuelve: los elementos (solo lectura), para recorrerlos.
const std::vector<std::string>& Conjunto::getElementos() const {
    return elementos;
}

// Notación por extensión. Devuelve: texto como "{u1, u2}".
std::string Conjunto::aTexto() const {
    std::string s = "{";
    for (int i = 0; i < cardinalidad(); i++) {
        if (i > 0) s += ", ";
        s += elementos[i];
    }
    return s + "}";
}
