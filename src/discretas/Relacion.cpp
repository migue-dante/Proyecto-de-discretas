// Implementación de Relacion. Cada propiedad la escribimos como la vimos en
// clase: un "para todo" es un for que se detiene en el primer contraejemplo.
#include "discretas/Relacion.h"

// Recorremos los pares buscando uno igual a (a, b). Devuelve true si lo encuentra.
bool Relacion::contiene(const std::string& a, const std::string& b) const {
    for (const auto& p : pares) {
        if (p.first == a && p.second == b) return true;
    }
    return false;
}

// Primero miramos si el par ya estaba para no repetirlo, igual que en Conjunto.
// Devuelve true si lo agregó.
bool Relacion::agregar(const std::string& a, const std::string& b) {
    if (contiene(a, b)) return false;
    pares.push_back(std::make_pair(a, b));
    return true;
}

// El número de pares es el tamaño del vector, porque no dejamos repetidos.
int Relacion::cardinalidad() const { return static_cast<int>(pares.size()); }

// Devuelve los pares sin dejar modificarlos.
const std::vector<std::pair<std::string, std::string>>& Relacion::getPares() const {
    return pares;
}

// Dominio: vamos guardando la primera componente de cada par en un Conjunto.
// Si un elemento sale en varios pares, el Conjunto lo guarda una sola vez.
Conjunto Relacion::dominio() const {
    Conjunto d;
    for (const auto& p : pares) d.agregar(p.first);
    return d;
}

// Imagen: lo mismo que el dominio, pero con la segunda componente.
Conjunto Relacion::imagen() const {
    Conjunto im;
    for (const auto& p : pares) im.agregar(p.second);
    return im;
}

// Para que sea función, un mismo a no puede tener dos imágenes. Comparamos
// todos los pares entre sí: si dos tienen el mismo a y distinto b, no es función.
bool Relacion::esFuncion() const {
    for (const auto& p : pares) {
        for (const auto& q : pares) {
            if (p.first == q.first && p.second != q.second) return false;
        }
    }
    return true;
}

// Reflexiva sobre S: para cada x de S buscamos el par (x, x). Si falta uno,
// devolvemos false.
bool Relacion::esReflexiva(const Conjunto& S) const {
    for (const std::string& x : S.getElementos()) {
        if (!contiene(x, x)) return false;
    }
    return true;
}

// Irreflexiva: si encontramos un par con las dos componentes iguales, no lo es.
bool Relacion::esIrreflexiva() const {
    for (const auto& p : pares) {
        if (p.first == p.second) return false;
    }
    return true;
}

// Simétrica: para cada (a, b) buscamos su inverso (b, a). Si alguno no lo
// tiene, devolvemos false.
bool Relacion::esSimetrica() const {
    for (const auto& p : pares) {
        if (!contiene(p.second, p.first)) return false;
    }
    return true;
}

// Antisimétrica: falla si hay un par (a, b) con a distinto de b cuyo inverso
// (b, a) también está.
bool Relacion::esAntisimetrica() const {
    for (const auto& p : pares) {
        if (p.first != p.second && contiene(p.second, p.first)) return false;
    }
    return true;
}

// Transitiva: para cada (a, b) miramos los pares que empiezan en b, o sea los
// (b, c), y exigimos que esté (a, c). El primero que falte es el contraejemplo.
bool Relacion::esTransitiva() const {
    for (const auto& p : pares) {
        for (const auto& q : pares) {
            if (p.second == q.first && !contiene(p.first, q.second)) return false;
        }
    }
    return true;
}

// Arma el texto "{(a, b), (c, d), ...}". Si no hay pares escribimos "∅".
std::string Relacion::aTexto() const {
    if (pares.empty()) return "∅";
    std::string s = "{";
    for (int i = 0; i < cardinalidad(); i++) {
        if (i > 0) s += ", ";
        s += "(" + pares[i].first + ", " + pares[i].second + ")";
    }
    return s + "}";
}

// Producto cartesiano: con dos for anidados juntamos cada elemento de A con
// cada elemento de B. Devuelve la relación con todos esos pares.
Relacion Relacion::productoCartesiano(const Conjunto& A, const Conjunto& B) {
    Relacion r;
    for (const std::string& a : A.getElementos()) {
        for (const std::string& b : B.getElementos()) r.agregar(a, b);
    }
    return r;
}
