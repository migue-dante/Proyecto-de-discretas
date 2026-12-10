// Relacion: una relación binaria R ⊆ A × B, o sea un conjunto de pares (a, b).
// En el modelo la usamos para Publica ⊆ U × L y para SeHospedóCon ⊆ U × U.
// Igual que en Conjunto, el vector de pares solo sirve para guardarlos; que no
// haya pares repetidos lo controlamos nosotros en agregar().
#pragma once

#include <string>
#include <utility>
#include <vector>
#include "discretas/Conjunto.h"

class Relacion {
protected:
    std::vector<std::pair<std::string, std::string>> pares;

public:
    // Devuelve true si el par (a, b) está en la relación.
    bool contiene(const std::string& a, const std::string& b) const;

    // Agrega (a, b) si todavía no está. Devuelve true si lo agregó.
    bool agregar(const std::string& a, const std::string& b);

    // Cuántos pares tiene la relación.
    int cardinalidad() const;

    // Dominio: las primeras componentes de los pares.
    Conjunto dominio() const;

    // Imagen o rango: las segundas componentes de los pares.
    Conjunto imagen() const;

    // ¿Es función? Sí, si ningún a aparece con dos imágenes distintas.
    bool esFuncion() const;

    // Reflexiva sobre S: para todo x de S está el par (x, x).
    bool esReflexiva(const Conjunto& S) const;

    // Irreflexiva: ningún par es de la forma (x, x).
    bool esIrreflexiva() const;

    // Simétrica: si está (a, b), también está (b, a).
    bool esSimetrica() const;

    // Antisimétrica: si están (a, b) y (b, a), entonces a = b.
    bool esAntisimetrica() const;

    // Transitiva: si están (a, b) y (b, c), también está (a, c).
    bool esTransitiva() const;

    // Deja ver los pares sin poder cambiarlos.
    const std::vector<std::pair<std::string, std::string>>& getPares() const;

    // Escribe la relación por extensión, por ejemplo "{(u1, l1), (u1, l2)}", o "∅".
    std::string aTexto() const;

    // Producto cartesiano A × B: todos los pares (a, b) con a en A y b en B.
    static Relacion productoCartesiano(const Conjunto& A, const Conjunto& B);
};
