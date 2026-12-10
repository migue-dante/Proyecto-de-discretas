// Conjunto: un conjunto finito de identificadores como "u1" o "l1".
//
// Por qué guardamos en un std::vector: necesitábamos algún lugar donde poner
// los elementos, y el profe nos permitió usar vector solo para eso, para
// guardar. Un vector por sí solo NO es un conjunto: acepta repetidos y le
// importa el orden. Por eso las reglas de conjunto las pusimos nosotros:
// agregar() revisa primero si el elemento ya está (así nunca hay repetidos) y
// esIgualA() compara por doble contenencia (así el orden no cuenta).
// No usamos std::set a propósito, porque ya trae todo eso hecho y la idea era
// programar nosotros la pertenencia, la unión, la intersección, la diferencia
// y la contenencia, como pide el enunciado.
#pragma once

#include <string>
#include <vector>

class Conjunto {
private:
    std::vector<std::string> elementos;

public:
    // Crea el conjunto vacío.
    Conjunto();

    // Pertenencia (x ∈ A). Recibe x y devuelve true si x está en el conjunto.
    bool contiene(const std::string& x) const;

    // Mete x solo si no estaba, porque en un conjunto no hay repetidos.
    // Devuelve true si lo agregó y false si ya estaba.
    bool agregar(const std::string& x);

    // Cardinalidad |A|: cuántos elementos tiene.
    int cardinalidad() const;

    // Devuelve true si el conjunto es vacío.
    bool estaVacio() const;

    // Unión A ∪ B: lo que está en A o en B.
    Conjunto unir(const Conjunto& otro) const;

    // Intersección A ∩ B: lo que está en A y también en B.
    Conjunto interseccion(const Conjunto& otro) const;

    // Diferencia A − B: lo que está en A pero no en B.
    Conjunto diferencia(const Conjunto& otro) const;

    // A ⊆ B: todo elemento de A está en B.
    bool esSubconjuntoDe(const Conjunto& otro) const;

    // A = B: A ⊆ B y B ⊆ A.
    bool esIgualA(const Conjunto& otro) const;

    // Disjuntos: no tienen elementos en común (A ∩ B = ∅).
    bool sonDisjuntos(const Conjunto& otro) const;

    // Deja ver los elementos sin poder cambiarlos, para recorrerlos con un for.
    const std::vector<std::string>& getElementos() const;

    // Escribe el conjunto por extensión, por ejemplo "{u1, u2}", o "∅" si está vacío.
    std::string aTexto() const;
};
