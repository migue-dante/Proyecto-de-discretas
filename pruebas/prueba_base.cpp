// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// prueba_base: pruebas rápidas de la base (Conjunto y dominio).
// Compilar desde la raíz del repo:
//   g++ -std=c++17 -Wall -Wextra -Isrc pruebas/prueba_base.cpp src/*/*.cpp -o prueba_base
// Responsable: Miguel (base).
#include <iostream>
#include <string>
#include "app/Plataforma.h"
#include "discretas/Conjunto.h"

static int fallos = 0;

// Imprime OK o FALLA según la condición. Recibe: nombre de la prueba y condición.
static void revisar(const std::string& nombre, bool condicion) {
    std::cout << (condicion ? "  OK    " : "  FALLA ") << nombre << "\n";
    if (!condicion) fallos++;
}

// Ejecuta todas las pruebas. Devuelve: 0 si todas pasan, 1 si alguna falla.
int main() {
    Conjunto A, B;
    A.agregar("u1"); A.agregar("u2"); A.agregar("u2"); // el repetido no entra
    B.agregar("u2"); B.agregar("u3");

    std::cout << "Conjunto (A = " << A.aTexto() << ", B = " << B.aTexto() << ")\n";
    revisar("|A| = 2 (sin repetidos)", A.cardinalidad() == 2);
    revisar("u1 ∈ A", A.contiene("u1"));
    revisar("u3 ∉ A", !A.contiene("u3"));
    revisar("A ∪ B = {u1, u2, u3}", A.unir(B).cardinalidad() == 3);
    revisar("A ∩ B = {u2}", A.interseccion(B).aTexto() == "{u2}");
    revisar("A − B = {u1}", A.diferencia(B).aTexto() == "{u1}");
    revisar("A ∩ B ⊆ A", A.interseccion(B).esSubconjuntoDe(A));
    revisar("A no ⊆ B", !A.esSubconjuntoDe(B));
    revisar("∅ ⊆ A (vacuamente)", Conjunto().esSubconjuntoDe(A));
    revisar("A − B y B son disjuntos", A.diferencia(B).sonDisjuntos(B));
    revisar("A ∪ B = B ∪ A", A.unir(B).esIgualA(B.unir(A)));

    Plataforma p;
    p.registrarUsuario("u1", "Ana", "ana@correo.com", "Cali");
    p.crearCategoria("c1", "Casa");
    p.publicarAlojamiento("l1", "u1", "c1", 100000, "Casa grande");
    std::cout << "Plataforma\n";
    revisar("u1 ∈ U", p.existeUsuario("u1"));
    revisar("no deja usuario repetido", !p.registrarUsuario("u1", "X", "x", "x").esExito());
    revisar("buscarAlojamiento da anf(l1) = u1",
            p.buscarAlojamiento("l1") != nullptr &&
            p.buscarAlojamiento("l1")->getIdAnfitrion() == "u1");
    revisar("buscar algo que no existe da nullptr", p.buscarUsuario("zz") == nullptr);
    revisar("L = {l1}", p.conjuntoAlojamientos().aTexto() == "{l1}");

    std::cout << (fallos == 0 ? "Todo bien.\n" : "Hay fallos.\n");
    return fallos == 0 ? 0 : 1;
}
