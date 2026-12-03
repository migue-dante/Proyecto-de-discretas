// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Relacion.
// TODO(integrante 2): reemplazar cada cuerpo pendiente por la versión real.
// Los cuerpos de abajo son marcadores para que el proyecto compile.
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

// ---- Pendientes del integrante 2 ----
Conjunto Relacion::dominio() const { return Conjunto(); }             // TODO(integrante 2)
Conjunto Relacion::imagen() const { return Conjunto(); }              // TODO(integrante 2)
bool Relacion::esFuncion() const { return false; }                    // TODO(integrante 2)
bool Relacion::esReflexiva(const Conjunto&) const { return false; }   // TODO(integrante 2)
bool Relacion::esIrreflexiva() const { return false; }                // TODO(integrante 2)
bool Relacion::esSimetrica() const { return false; }                  // TODO(integrante 2)
bool Relacion::esAntisimetrica() const { return false; }              // TODO(integrante 2)
bool Relacion::esTransitiva() const { return false; }                 // TODO(integrante 2)
std::string Relacion::aTexto() const { return "{}"; }                 // TODO(integrante 2)
Relacion Relacion::productoCartesiano(const Conjunto&, const Conjunto&) {
    return Relacion();                                                // TODO(integrante 2)
}
