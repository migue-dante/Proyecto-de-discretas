// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Funcion.
// TODO(integrante 2): reemplazar cada cuerpo pendiente por la versión real.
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

// ---- Pendientes del integrante 2 ----
bool Funcion::esTotal(const Conjunto&) const { return false; }          // TODO(integrante 2)
bool Funcion::esInyectiva() const { return false; }                     // TODO(integrante 2)
bool Funcion::esSobreyectiva(const Conjunto&) const { return false; }   // TODO(integrante 2)
Funcion Funcion::compuestaCon(const Funcion&) const { return Funcion(); } // TODO(integrante 2)
