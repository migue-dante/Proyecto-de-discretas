// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Docente: Luis Germán Toro Pareja
// Número de grupo:
// Proyecto Final
//
// EJEMPLO 1 (ilustrativo, no es la entrega): un Conjunto hecho a mano.
// Muestra U (usuarios), A (anfitriones) y H (huéspedes) del modelo Airbnb,
// y las propiedades A ⊆ U y A ∩ H ≠ ∅ del criterio 2.
//
// Compilar:  g++ -std=c++17 -Wall ejemplos/01_conjuntos.cpp -o ej1

#include <iostream>
#include <string>
#include <vector>

// Un conjunto de textos ("u1", "a2", ...). El vector solo GUARDA los
// elementos; todas las operaciones (unión, intersección, ⊆) están a mano.
class Conjunto {
private:
    std::vector<std::string> elementos;

public:
    // Pertenencia: x ∈ this. Recorre los elementos hasta encontrar x.
    // Recibe: x. Devuelve: true si x está en el conjunto.
    bool contiene(const std::string& x) const {
        for (const std::string& e : elementos) {
            if (e == x) return true;
        }
        return false;
    }

    // Agrega x solo si no está (en un conjunto no hay repetidos).
    // Recibe: x. Devuelve: true si lo agregó, false si ya estaba.
    bool agregar(const std::string& x) {
        if (contiene(x)) return false;
        elementos.push_back(x);
        return true;
    }

    // Cardinalidad |this|. Devuelve: cuántos elementos tiene.
    int cardinalidad() const {
        return static_cast<int>(elementos.size());
    }

    // Unión: this ∪ otro = {x | x ∈ this ∨ x ∈ otro}.
    // Recibe: otro conjunto. Devuelve: un conjunto nuevo.
    Conjunto unir(const Conjunto& otro) const {
        Conjunto r = *this;                      // copia de this
        for (const std::string& e : otro.elementos) r.agregar(e);
        return r;
    }

    // Intersección: this ∩ otro = {x | x ∈ this ∧ x ∈ otro}.
    // Recibe: otro conjunto. Devuelve: un conjunto nuevo.
    Conjunto interseccion(const Conjunto& otro) const {
        Conjunto r;
        for (const std::string& e : elementos) {
            if (otro.contiene(e)) r.agregar(e);
        }
        return r;
    }

    // Subconjunto: this ⊆ otro  ≡  ∀x (x ∈ this → x ∈ otro).
    // El "para todo" es un for que corta apenas encuentra un contraejemplo.
    // Recibe: otro conjunto. Devuelve: true si this ⊆ otro.
    bool esSubconjuntoDe(const Conjunto& otro) const {
        for (const std::string& e : elementos) {
            if (!otro.contiene(e)) return false;   // contraejemplo: e ∉ otro
        }
        return true;
    }

    // Texto con notación por extensión, por ejemplo {u1, u2}.
    // Devuelve: el conjunto como string.
    std::string aTexto() const {
        std::string s = "{";
        for (int i = 0; i < cardinalidad(); i++) {
            if (i > 0) s += ", ";
            s += elementos[i];
        }
        return s + "}";
    }
};

// Programa de prueba: arma U, A y H con datos del anexo y revisa propiedades.
int main() {
    Conjunto U;                                   // usuarios registrados
    U.agregar("u1"); U.agregar("u2"); U.agregar("u3"); U.agregar("u4");

    Conjunto A;                                   // anfitriones (en el proyecto se CALCULA)
    A.agregar("u1"); A.agregar("u3");

    Conjunto H;                                   // huéspedes (los que reservaron)
    H.agregar("u2"); H.agregar("u4"); H.agregar("u1");

    std::cout << "U = " << U.aTexto() << "  |U| = " << U.cardinalidad() << "\n";
    std::cout << "A = " << A.aTexto() << "\n";
    std::cout << "H = " << H.aTexto() << "\n";
    std::cout << "A U H = " << A.unir(H).aTexto() << "\n";
    std::cout << "A n H = " << A.interseccion(H).aTexto()
              << "  (u1 es anfitrion y huesped a la vez)\n";
    std::cout << "A subconjunto de U? " << (A.esSubconjuntoDe(U) ? "si" : "no") << "\n";

    Conjunto X;                                   // un caso que NO es subconjunto
    X.agregar("u1"); X.agregar("u9");
    std::cout << "{u1, u9} subconjunto de U? " << (X.esSubconjuntoDe(U) ? "si" : "no")
              << "  (u9 no esta registrado)\n";
    return 0;
}
