// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Funcion: una relación donde cada elemento tiene UNA sola imagen.
// Hereda de Relacion porque en el curso una función ES una relación.
// Ejemplos del modelo: anf: L → U, cat: L → C, hue: R → U, alo: R → L.
// Responsable de la implementación (Funcion.cpp): integrante 2.
#pragma once

#include <string>
#include "discretas/Relacion.h"

class Funcion : public Relacion {
public:
    // Agrega (a, b) solo si a todavía no tiene imagen; así nunca deja
    // de ser función. Devuelve: true si lo agregó.
    // (Oculta a Relacion::agregar; no usa virtual.)
    bool agregar(const std::string& a, const std::string& b);

    // f(a). Devuelve: la imagen de a, o "" si a no está en el dominio.
    std::string evaluar(const std::string& a) const;

    // Total sobre D: ∀x ∈ D, x tiene imagen.
    bool esTotal(const Conjunto& D) const;

    // Inyectiva: ∀a1 ∀a2 (f(a1) = f(a2) → a1 = a2).
    bool esInyectiva() const;

    // Sobreyectiva sobre B: ∀b ∈ B ∃a f(a) = b.
    bool esSobreyectiva(const Conjunto& B) const;

    // Composición: (this ∘ g)(x) = this(g(x)).
    // Ejemplo R5: anf.compuestaCon(alo) da el anfitrión de cada reserva.
    Funcion compuestaCon(const Funcion& g) const;
};
