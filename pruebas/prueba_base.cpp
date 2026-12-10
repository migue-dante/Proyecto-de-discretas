// prueba_base: nuestras pruebas automáticas. Revisan Conjunto, Relacion,
// Funcion, las reglas R1 a R6, las validaciones de entrada y el ejemplo.
// Las hicimos para comprobar de una vez que todo sigue bien después de cada cambio.
// Se compila desde la carpeta del proyecto:
//   g++ -std=c++17 -Wall -Wextra -Isrc pruebas/prueba_base.cpp src/*/*.cpp -o prueba_base
#include <iostream>
#include <string>
#include "app/DatosEjemplo.h"
#include "app/Plataforma.h"
#include "discretas/Conjunto.h"

static int fallos = 0;

// Imprime OK o FALLA según la condición, con el nombre de la prueba al lado.
static void revisar(const std::string& nombre, bool condicion) {
    std::cout << (condicion ? "  OK    " : "  FALLA ") << nombre << "\n";
    if (!condicion) fallos++;
}

// Corre todas las pruebas. Devuelve 0 si todas pasan y 1 si alguna falla.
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
    revisar("el vacío se escribe ∅", Conjunto().aTexto() == "∅");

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
    revisar("un usuario con id 'l5' se rechaza (U y L disjuntos)",
            !p.registrarUsuario("l5", "X", "x@correo.com", "Cali").esExito());
    revisar("un alojamiento con id 'u7' se rechaza",
            !p.publicarAlojamiento("u7", "u1", "c1", 1000, "x").esExito());
    revisar("correo sin @ se rechaza",
            !p.registrarUsuario("u2", "Beto", "beto.correo.com", "Cali").esExito());
    revisar("correo repetido se rechaza",
            !p.registrarUsuario("u3", "Caro", "ana@correo.com", "Cali").esExito());
    revisar("usuario con datos correctos se acepta",
            p.registrarUsuario("u2", "Beto", "beto@correo.com", "Cali").esExito());


    std::cout << "Relacion y Funcion\n";
    Relacion S;
    S.agregar("u2", "u1"); S.agregar("u3", "u2");
    revisar("S irreflexiva", S.esIrreflexiva());
    revisar("S no simétrica", !S.esSimetrica());
    revisar("S no transitiva (falta (u3, u1))", !S.esTransitiva());
    revisar("dom(S) = {u2, u3}", S.dominio().aTexto() == "{u2, u3}");
    revisar("|A × B| = |A|·|B| = 4", Relacion::productoCartesiano(A, B).cardinalidad() == 4);
    Funcion f;
    f.agregar("l1", "u1"); f.agregar("l2", "u1");
    revisar("Funcion no acepta dos imágenes para l1", !f.agregar("l1", "u2"));
    revisar("f no inyectiva (l1 y l2 van a u1)", !f.esInyectiva());

    std::cout << "Escenario y reglas\n";
    Plataforma e;
    DatosEjemplo::cargar(e);
    revisar("al menos 6 huéspedes", e.huespedes().cardinalidad() >= 6);
    revisar("al menos 3 anfitriones", e.anfitriones().cardinalidad() >= 3);
    revisar("al menos 4 alojamientos", e.getAlojamientos().size() >= 4);
    revisar("R1–R6 se cumplen", e.verificarReglas().esExito());
    int reservasAntes = static_cast<int>(e.getReservas().size());
    int alojAntes = static_cast<int>(e.getAlojamientos().size());
    revisar("R3 rechaza auto-reserva", !e.reservar("rx", "u1", "l2", "2027-01-01").esExito());
    revisar("R4 rechaza duplicado",
            !e.publicarAlojamiento("lx", "u1", "c1", 180000,
                                   "Apartamento de dos habitaciones cerca al centro").esExito());
    revisar("R1 rechaza anfitrión no registrado",
            !e.publicarAlojamiento("ly", "u99", "c1", 1000, "x").esExito());
    revisar("R2 rechaza categoría inexistente",
            !e.publicarAlojamiento("lz", "u1", "c99", 1000, "x").esExito());
    revisar("R6 rechaza l3 el 2026-12-20 (ya lo tiene r2)",
            !e.reservar("ry", "u8", "l3", "2026-12-20").esExito());
    revisar("fecha 'mañana' se rechaza", !e.reservar("rz", "u8", "l3", "mañana").esExito());
    revisar("fecha 2027-02-30 se rechaza", !e.reservar("rz", "u8", "l3", "2027-02-30").esExito());
    revisar("fecha 2027-13-01 se rechaza", !e.reservar("rz", "u8", "l3", "2027-13-01").esExito());
    revisar("tras los rechazos nada cambió (deshacer)",
            static_cast<int>(e.getReservas().size()) == reservasAntes &&
            static_cast<int>(e.getAlojamientos().size()) == alojAntes);
    revisar("SeHospedóCon es irreflexiva", e.relacionSeHospedoCon().esIrreflexiva());
    revisar("A ⊆ U", e.anfitriones().esSubconjuntoDe(e.conjuntoUsuarios()));
    Funcion comp = e.funcionAnfitrion().compuestaCon(e.funcionAlojamiento());
    revisar("ane = anf ∘ alo (R5)", comp.cardinalidad() == e.funcionAnfitrionReserva().cardinalidad());
    revisar("2028-02-29 se acepta (2028 es bisiesto)",
            e.reservar("r50", "u8", "l3", "2028-02-29").esExito());
    revisar("R6 deja reservar un día liberado por una cancelada (r3, l4, 2026-12-24)",
            e.reservar("r51", "u2", "l4", "2026-12-24").esExito());

    std::cout << "Conflictos de la opción 8 después de crear datos a mano\n";
    Plataforma d;
    DatosEjemplo::cargar(d);
    d.registrarUsuario("u10", "Demo", "demo@correo.com", "Cali");
    d.publicarAlojamiento("l6", "u10", "c2", 300000, "Casa de prueba");
    d.reservar("r8", "u4", "l6", "2027-03-01");
    std::vector<std::pair<std::string, Resultado>> lista = DatosEjemplo::probarConflictos(d);
    bool ningunoAceptado = true;
    for (const auto& intento : lista) {
        if (intento.second.esExito()) ningunoAceptado = false;
    }
    revisar("ningún intento de la opción 8 se acepta", ningunoAceptado);
    revisar("el 1.º lo detiene R3", lista.at(0).second.getMensaje().substr(0, 2) == "R3");
    revisar("el 2.º lo detiene R4", lista.at(1).second.getMensaje().substr(0, 2) == "R4");
    revisar("el 3.º lo detiene R1", lista.at(2).second.getMensaje().substr(0, 2) == "R1");
    revisar("el 4.º lo detiene R2", lista.at(3).second.getMensaje().substr(0, 2) == "R2");
    revisar("el 5.º lo detiene R6", lista.at(4).second.getMensaje().substr(0, 2) == "R6");

    std::cout << (fallos == 0 ? "Todo bien.\n" : "Hay fallos.\n");
    return fallos == 0 ? 0 : 1;
}
