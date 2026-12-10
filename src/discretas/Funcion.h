// Funcion: una relación en la que cada elemento tiene una sola imagen.
// La hicimos heredar de Relacion porque en clase vimos que una función es un
// caso particular de relación; así reutilizamos los pares, el dominio y la imagen.
// En el modelo: anf: L → U, cat: L → C, hue: R → U, alo: R → L y ane: R → U.
#pragma once

#include <string>
#include "discretas/Relacion.h"

class Funcion : public Relacion {
public:
    // Agrega (a, b) solo si a todavía no tiene imagen; así nunca deja de ser
    // función. Devuelve true si lo agregó.
    // Tapa al agregar de Relacion. No usamos virtual porque no lo necesitamos.
    bool agregar(const std::string& a, const std::string& b);

    // Calcula f(a). Devuelve la imagen de a, o "" si a no está en el dominio.
    std::string evaluar(const std::string& a) const;

    // Total sobre D: todo elemento de D tiene imagen.
    bool esTotal(const Conjunto& D) const;

    // Inyectiva: dos elementos distintos nunca tienen la misma imagen.
    bool esInyectiva() const;

    // Sobreyectiva sobre B: todo elemento de B es imagen de alguien.
    bool esSobreyectiva(const Conjunto& B) const;

    // Composición f ∘ g, es decir, x se manda a f(g(x)).
    // La usamos para R5: anf.compuestaCon(alo) da el anfitrión de cada reserva.
    Funcion compuestaCon(const Funcion& g) const;
};
