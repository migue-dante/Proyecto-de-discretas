// Implementación de Funcion.
#include "discretas/Funcion.h"

// Antes de agregar (a, b) revisamos que a no tenga ya una imagen. Si la tiene,
// no lo dejamos entrar, porque entonces dejaría de ser función.
// Devuelve true si lo agregó y false si a ya tenía imagen.
bool Funcion::agregar(const std::string& a, const std::string& b) {
    for (const auto& p : pares) {
        if (p.first == a) return false;   // a ya tiene imagen
    }
    return Relacion::agregar(a, b);
}

// Buscamos el par que empieza por a y devolvemos su segunda componente.
// Si no hay ninguno, a no está en el dominio y devolvemos "".
std::string Funcion::evaluar(const std::string& a) const {
    for (const auto& p : pares) {
        if (p.first == a) return p.second;
    }
    return "";
}

// Total sobre D: a cada x de D le pedimos su imagen. Si alguno no tiene,
// devolvemos false.
bool Funcion::esTotal(const Conjunto& D) const {
    for (const std::string& x : D.getElementos()) {
        if (evaluar(x) == "") return false;
    }
    return true;
}

// Inyectiva: comparamos los pares de dos en dos. Si dos elementos distintos
// van a la misma imagen, no es inyectiva.
bool Funcion::esInyectiva() const {
    for (const auto& p : pares) {
        for (const auto& q : pares) {
            if (p.second == q.second && p.first != q.first) return false;
        }
    }
    return true;
}

// Sobreyectiva sobre B: que todo elemento de B sea imagen de alguien es lo
// mismo que decir que B está contenido en la imagen, y eso ya lo sabíamos hacer.
bool Funcion::esSobreyectiva(const Conjunto& B) const {
    return B.esSubconjuntoDe(imagen());
}

// Composición: para cada par (x, y) de g calculamos f(y). Si existe, guardamos
// (x, f(y)). Así sale la función que manda x a f(g(x)).
Funcion Funcion::compuestaCon(const Funcion& g) const {
    Funcion h;
    for (const auto& p : g.getPares()) {
        std::string z = evaluar(p.second);
        if (z != "") h.agregar(p.first, z);
    }
    return h;
}
