// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Funcion.
// Responsable: integrante 2.
#include "discretas/Funcion.h"

// agregar y evaluar ya están porque Plataforma los necesita para las vistas.
bool Funcion::agregar(const std::string& a, const std::string& b) {
    for (const auto& p : pares) {
        if (p.first == a) return false;   // a ya tiene imagen
    }
    return Relacion::agregar(a, b);
}

// f(a). Recibe: a. Devuelve: su imagen, o "" si a no está en el dominio.
std::string Funcion::evaluar(const std::string& a) const {
    for (const auto& p : pares) {
        if (p.first == a) return p.second;
    }
    return "";
}

// Total sobre D: ∀x ∈ D, x tiene imagen. Recibe: D.
// Devuelve: false en el primer x de D sin imagen.
bool Funcion::esTotal(const Conjunto& D) const {
    for (const std::string& x : D.getElementos()) {
        if (evaluar(x) == "") return false;
    }
    return true;
}

// Inyectiva: ∀a1 ∀a2 (f(a1) = f(a2) → a1 = a2).
// Devuelve: false si dos elementos distintos tienen la misma imagen.
bool Funcion::esInyectiva() const {
    for (const auto& p : pares) {
        for (const auto& q : pares) {
            if (p.second == q.second && p.first != q.first) return false;
        }
    }
    return true;
}

// Sobreyectiva sobre B: ∀b ∈ B ∃a f(a) = b, es decir, B ⊆ imagen(f).
// Recibe: el codominio B. Devuelve: true si cada b ∈ B tiene preimagen.
bool Funcion::esSobreyectiva(const Conjunto& B) const {
    return B.esSubconjuntoDe(imagen());
}

// Composición (this ∘ g)(x) = this(g(x)). Para cada (x, y) de g, si y tiene
// imagen en this, agrega (x, this(y)). Recibe: g. Devuelve: la compuesta.
Funcion Funcion::compuestaCon(const Funcion& g) const {
    Funcion h;
    for (const auto& p : g.getPares()) {
        std::string z = evaluar(p.second);
        if (z != "") h.agregar(p.first, z);
    }
    return h;
}
