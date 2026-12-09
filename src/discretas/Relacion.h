// Relacion: relación binaria R ⊆ A × B, guardada como lista de pares (a, b).
// Ejemplos del modelo: Publica ⊆ U × L, SeHospedóCon ⊆ U × U.
#pragma once

#include <string>
#include <utility>
#include <vector>
#include "discretas/Conjunto.h"

class Relacion {
protected:
    std::vector<std::pair<std::string, std::string>> pares;

public:
    // ¿(a, b) ∈ R?
    bool contiene(const std::string& a, const std::string& b) const;

    // Agrega (a, b) si no está. Devuelve: true si lo agregó.
    bool agregar(const std::string& a, const std::string& b);

    // |R|: número de pares.
    int cardinalidad() const;

    // Dominio: {a | ∃b (a, b) ∈ R}.
    Conjunto dominio() const;

    // Imagen (rango): {b | ∃a (a, b) ∈ R}.
    Conjunto imagen() const;

    // ¿Es función? ∀a ∀b ∀c ((a,b) ∈ R ∧ (a,c) ∈ R → b = c).
    bool esFuncion() const;

    // Reflexiva sobre S: ∀x ∈ S (x, x) ∈ R.
    bool esReflexiva(const Conjunto& S) const;

    // Irreflexiva: ∀x (x, x) ∉ R.
    bool esIrreflexiva() const;

    // Simétrica: ∀a ∀b ((a,b) ∈ R → (b,a) ∈ R).
    bool esSimetrica() const;

    // Antisimétrica: ∀a ∀b ((a,b) ∈ R ∧ (b,a) ∈ R → a = b).
    bool esAntisimetrica() const;

    // Transitiva: ∀a ∀b ∀c ((a,b) ∈ R ∧ (b,c) ∈ R → (a,c) ∈ R).
    bool esTransitiva() const;

    // Devuelve los pares (solo lectura).
    const std::vector<std::pair<std::string, std::string>>& getPares() const;

    // Notación por extensión: "{(u1, l1), (u1, l2)}". La vacía se escribe ∅.
    std::string aTexto() const;

    // Producto cartesiano A × B = {(a, b) | a ∈ A ∧ b ∈ B}.
    static Relacion productoCartesiano(const Conjunto& A, const Conjunto& B);
};
