// Implementación de Conjunto. Todas las operaciones las hicimos a mano
// recorriendo el vector; el vector solo guarda los elementos.
#include "discretas/Conjunto.h"

// Arranca vacío: el vector empieza sin elementos.
Conjunto::Conjunto() {}

// Recorremos los elementos hasta encontrar x. Es un "existe": apenas lo
// encontramos devolvemos true; si se acaba el for, no estaba.
bool Conjunto::contiene(const std::string& x) const {
    for (const std::string& e : elementos) {
        if (e == x) return true;
    }
    return false;
}

// Antes de meter x preguntamos si ya está. Así el vector nunca guarda
// repetidos y se comporta como un conjunto.
// Devuelve true si lo agregó y false si ya estaba.
bool Conjunto::agregar(const std::string& x) {
    if (contiene(x)) return false;
    elementos.push_back(x);
    return true;
}

// Como no hay repetidos, el tamaño del vector es la cardinalidad.
int Conjunto::cardinalidad() const {
    return static_cast<int>(elementos.size());
}

// Devuelve true si no hay ningún elemento.
bool Conjunto::estaVacio() const {
    return elementos.empty();
}

// Unión: copiamos este conjunto y le vamos agregando lo del otro.
// No hay que preocuparse por repetidos porque agregar() ya los descarta.
Conjunto Conjunto::unir(const Conjunto& otro) const {
    Conjunto r = *this;
    for (const std::string& e : otro.elementos) r.agregar(e);
    return r;
}

// Intersección: nos quedamos con lo de este conjunto que también está en el otro.
Conjunto Conjunto::interseccion(const Conjunto& otro) const {
    Conjunto r;
    for (const std::string& e : elementos) {
        if (otro.contiene(e)) r.agregar(e);
    }
    return r;
}

// Diferencia: nos quedamos con lo de este conjunto que NO está en el otro.
Conjunto Conjunto::diferencia(const Conjunto& otro) const {
    Conjunto r;
    for (const std::string& e : elementos) {
        if (!otro.contiene(e)) r.agregar(e);
    }
    return r;
}

// Contenencia: es un "para todo". Revisamos cada elemento y, si uno no está
// en el otro conjunto, ese es el contraejemplo y devolvemos false de una vez.
bool Conjunto::esSubconjuntoDe(const Conjunto& otro) const {
    for (const std::string& e : elementos) {
        if (!otro.contiene(e)) return false;
    }
    return true;
}

// Igualdad por doble contenencia, como en clase: A ⊆ B y B ⊆ A.
// Lo hicimos así para que el orden en que se guardaron no importe.
bool Conjunto::esIgualA(const Conjunto& otro) const {
    return esSubconjuntoDe(otro) && otro.esSubconjuntoDe(*this);
}

// Son disjuntos si la intersección queda vacía.
bool Conjunto::sonDisjuntos(const Conjunto& otro) const {
    return interseccion(otro).estaVacio();
}

// Devuelve el vector sin dejar modificarlo, para poder recorrerlo afuera.
const std::vector<std::string>& Conjunto::getElementos() const {
    return elementos;
}

// Arma el texto "{u1, u2, ...}" separando con comas. Si está vacío escribimos
// "∅", igual que en el informe.
std::string Conjunto::aTexto() const {
    if (estaVacio()) return "∅";
    std::string s = "{";
    for (int i = 0; i < cardinalidad(); i++) {
        if (i > 0) s += ", ";
        s += elementos[i];
    }
    return s + "}";
}
