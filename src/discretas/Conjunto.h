// Conjunto: un conjunto finito de identificadores ("u1", "l1", ...).
// El std::vector solo GUARDA los elementos. Todas las operaciones
// (∈, ∪, ∩, −, ⊆, disjuntos) están escritas a mano, como pide el enunciado.
#pragma once

#include <string>
#include <vector>

class Conjunto {
private:
    std::vector<std::string> elementos;

public:
    // Crea el conjunto vacío ∅.
    Conjunto();

    // Pertenencia: x ∈ this. Recibe: x. Devuelve: true si x está.
    bool contiene(const std::string& x) const;

    // Agrega x si no está (un conjunto no tiene repetidos).
    // Recibe: x. Devuelve: true si lo agregó, false si ya estaba.
    bool agregar(const std::string& x);

    // Cardinalidad |this|. Devuelve: cuántos elementos tiene.
    int cardinalidad() const;

    // ¿this = ∅? Devuelve: true si no tiene elementos.
    bool estaVacio() const;

    // Unión: this ∪ otro = {x | x ∈ this ∨ x ∈ otro}.
    Conjunto unir(const Conjunto& otro) const;

    // Intersección: this ∩ otro = {x | x ∈ this ∧ x ∈ otro}.
    Conjunto interseccion(const Conjunto& otro) const;

    // Diferencia: this − otro = {x | x ∈ this ∧ x ∉ otro}.
    Conjunto diferencia(const Conjunto& otro) const;

    // Subconjunto: this ⊆ otro ≡ ∀x (x ∈ this → x ∈ otro).
    bool esSubconjuntoDe(const Conjunto& otro) const;

    // Igualdad: this = otro ≡ this ⊆ otro ∧ otro ⊆ this.
    bool esIgualA(const Conjunto& otro) const;

    // Disjuntos: this ∩ otro = ∅.
    bool sonDisjuntos(const Conjunto& otro) const;

    // Devuelve los elementos (solo lectura), para recorrerlos con un for.
    const std::vector<std::string>& getElementos() const;

    // Notación por extensión, por ejemplo "{u1, u2}". El vacío se escribe ∅.
    std::string aTexto() const;
};
