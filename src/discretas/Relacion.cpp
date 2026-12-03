// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Relacion.
// Responsable: integrante 2.
#include "discretas/Relacion.h"

// ¿(a, b) ∈ R? Recibe: a y b. Devuelve: true si el par está.
bool Relacion::contiene(const std::string& a, const std::string& b) const {
    for (const auto& p : pares) {
        if (p.first == a && p.second == b) return true;
    }
    return false;
}

// Agrega (a, b) si no estaba. Recibe: a y b. Devuelve: true si lo agregó.
bool Relacion::agregar(const std::string& a, const std::string& b) {
    if (contiene(a, b)) return false;
    pares.push_back(std::make_pair(a, b));
    return true;
}

// |R|. Devuelve: el número de pares.
int Relacion::cardinalidad() const { return static_cast<int>(pares.size()); }

// Devuelve: los pares (solo lectura).
const std::vector<std::pair<std::string, std::string>>& Relacion::getPares() const {
    return pares;
}

// Dominio: {a | ∃b (a, b) ∈ R}. Recorre los pares y guarda cada primera
// componente (Conjunto::agregar evita repetidos). Devuelve: el conjunto.
Conjunto Relacion::dominio() const {
    Conjunto d;
    for (const auto& p : pares) d.agregar(p.first);
    return d;
}

// Imagen: {b | ∃a (a, b) ∈ R}. Igual que dominio con la segunda componente.
// Devuelve: el conjunto.
Conjunto Relacion::imagen() const {
    Conjunto im;
    for (const auto& p : pares) im.agregar(p.second);
    return im;
}

// ¿Es función? ∀a ∀b ∀c ((a,b) ∈ R ∧ (a,c) ∈ R → b = c).
// Busca un contraejemplo: dos pares con igual a y distinta imagen.
// Devuelve: true si no hay contraejemplo.
bool Relacion::esFuncion() const {
    for (const auto& p : pares) {
        for (const auto& q : pares) {
            if (p.first == q.first && p.second != q.second) return false;
        }
    }
    return true;
}

// Reflexiva sobre S: ∀x ∈ S (x, x) ∈ R. Recibe: S.
// Devuelve: false en el primer x de S sin su par (x, x).
bool Relacion::esReflexiva(const Conjunto& S) const {
    for (const std::string& x : S.getElementos()) {
        if (!contiene(x, x)) return false;
    }
    return true;
}

// Irreflexiva: ∀x (x, x) ∉ R. Devuelve: false si algún par es (x, x).
bool Relacion::esIrreflexiva() const {
    for (const auto& p : pares) {
        if (p.first == p.second) return false;
    }
    return true;
}

// Simétrica: ∀a ∀b ((a,b) ∈ R → (b,a) ∈ R).
// Devuelve: false si algún par no tiene su inverso.
bool Relacion::esSimetrica() const {
    for (const auto& p : pares) {
        if (!contiene(p.second, p.first)) return false;
    }
    return true;
}

// Antisimétrica: ∀a ∀b ((a,b) ∈ R ∧ (b,a) ∈ R → a = b).
// Devuelve: false si existen (a,b) y (b,a) con a ≠ b.
bool Relacion::esAntisimetrica() const {
    for (const auto& p : pares) {
        if (p.first != p.second && contiene(p.second, p.first)) return false;
    }
    return true;
}

// Transitiva: ∀a ∀b ∀c ((a,b) ∈ R ∧ (b,c) ∈ R → (a,c) ∈ R).
// Para cada par (a,b) y cada (b,c) que lo continúa, exige (a,c).
// Devuelve: false con el primer contraejemplo.
bool Relacion::esTransitiva() const {
    for (const auto& p : pares) {
        for (const auto& q : pares) {
            if (p.second == q.first && !contiene(p.first, q.second)) return false;
        }
    }
    return true;
}

// Notación por extensión. Devuelve: texto como "{(u1, l1), (u2, l3)}".
std::string Relacion::aTexto() const {
    std::string s = "{";
    for (int i = 0; i < cardinalidad(); i++) {
        if (i > 0) s += ", ";
        s += "(" + pares[i].first + ", " + pares[i].second + ")";
    }
    return s + "}";
}

// Producto cartesiano A × B = {(a, b) | a ∈ A ∧ b ∈ B}.
// Recibe: A y B. Devuelve: la relación con todos los pares.
Relacion Relacion::productoCartesiano(const Conjunto& A, const Conjunto& B) {
    Relacion r;
    for (const std::string& a : A.getElementos()) {
        for (const std::string& b : B.getElementos()) r.agregar(a, b);
    }
    return r;
}
