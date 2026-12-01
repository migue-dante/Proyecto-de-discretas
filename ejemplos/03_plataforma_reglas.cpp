// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Docente: Luis Germán Toro Pareja
// Número de grupo:
// Proyecto Final
//
// EJEMPLO 3 (ilustrativo, no es la entrega): el nivel (a) en pequeño.
// Plataforma guarda usuarios, alojamientos y reservas en vectores y las
// reglas R1, R3 y R4 son métodos escritos con for (los ∀ y ∃ del informe).
// Cada operación se APLICA, se VERIFICA y, si una regla falla, se DESHACE.
//
// Compilar:  g++ -std=c++17 -Wall ejemplos/03_plataforma_reglas.cpp -o ej3

#include <iostream>
#include <string>
#include <vector>

// Resultado de una operación o de una regla: si salió bien y por qué.
struct Resultado {
    bool exito;
    std::string mensaje;
};

// Un alojamiento guarda el ID de su anfitrión (no un puntero): así R1 puede fallar.
struct Alojamiento {
    std::string id;
    std::string idAnfitrion;
    int precio;
    std::string descripcion;
};

// Una reserva es la tupla (huésped, alojamiento, anfitrión, fecha).
struct Reserva {
    std::string id;
    std::string idHuesped;
    std::string idAlojamiento;
    std::string idAnfitrion;
    std::string fecha;
};

class Plataforma {
private:
    std::vector<std::string> usuarios;            // U (solo ids, para el ejemplo)
    std::vector<Alojamiento> alojamientos;        // L
    std::vector<Reserva> reservas;                // R

    // u ∈ U. Recibe: un id. Devuelve: true si es un usuario registrado.
    bool existeUsuario(const std::string& u) const {
        for (const std::string& x : usuarios) if (x == u) return true;
        return false;
    }

    // anf(l): busca el anfitrión del alojamiento l. Devuelve "" si l no existe.
    std::string anfitrionDe(const std::string& l) const {
        for (const Alojamiento& a : alojamientos) if (a.id == l) return a.idAnfitrion;
        return "";
    }

    // R1: ∀l ∈ L: anf(l) ∈ U.
    // Devuelve: éxito, o el contraejemplo (el alojamiento con anfitrión no registrado).
    Resultado verificarAnfitrionRegistrado() const {
        for (const Alojamiento& l : alojamientos) {
            if (!existeUsuario(l.idAnfitrion)) {
                return {false, "R1 violada: " + l.id + " tiene anfitrion " + l.idAnfitrion
                               + " que no esta en U"};
            }
        }
        return {true, ""};
    }

    // R3: ∀r ∈ R: hue(r) ≠ ane(r).
    // Devuelve: éxito, o la reserva donde el huésped es el anfitrión.
    Resultado verificarNoAutoReserva() const {
        for (const Reserva& r : reservas) {
            if (r.idHuesped == r.idAnfitrion) {
                return {false, "R3 violada: " + r.idHuesped + " intenta reservar su propio "
                               + r.idAlojamiento};
            }
        }
        return {true, ""};
    }

    // R4: ∀l1, l2 ∈ L: (anf, pre y des iguales) → l1 = l2.
    // Devuelve: éxito, o el par {l1, l2} que la rompe.
    Resultado verificarSinDuplicados() const {
        for (const Alojamiento& a : alojamientos) {
            for (const Alojamiento& b : alojamientos) {
                bool mismos = a.idAnfitrion == b.idAnfitrion && a.precio == b.precio
                              && a.descripcion == b.descripcion;
                if (mismos && a.id != b.id) {
                    return {false, "R4 violada: {" + a.id + ", " + b.id
                                   + "} son la misma publicacion"};
                }
            }
        }
        return {true, ""};
    }

    // Revisa todas las reglas en orden. Devuelve: la primera que falle, o éxito.
    Resultado verificarReglas() const {
        Resultado r = verificarAnfitrionRegistrado();
        if (!r.exito) return r;
        r = verificarNoAutoReserva();
        if (!r.exito) return r;
        return verificarSinDuplicados();
    }

public:
    // Registra un usuario. Recibe: su id. Devuelve: siempre éxito en este ejemplo.
    Resultado registrarUsuario(const std::string& id) {
        usuarios.push_back(id);
        return {true, "usuario " + id + " registrado"};
    }

    // Publica un alojamiento: aplica, verifica y deshace si alguna regla falla.
    // Recibe: id del alojamiento, anfitrión, precio y descripción.
    Resultado publicar(const std::string& id, const std::string& anf, int precio,
                       const std::string& des) {
        alojamientos.push_back({id, anf, precio, des});           // 1. aplicar
        Resultado r = verificarReglas();                          // 2. verificar
        if (!r.exito) { alojamientos.pop_back(); return r; }      // 3. deshacer
        return {true, id + " publicado"};
    }

    // Reserva un alojamiento. El anfitrión de la reserva se copia de anf(l) (R5).
    // Recibe: id de la reserva, huésped, alojamiento y fecha.
    Resultado reservar(const std::string& id, const std::string& hue,
                       const std::string& l, const std::string& fecha) {
        reservas.push_back({id, hue, l, anfitrionDe(l), fecha});
        Resultado r = verificarReglas();
        if (!r.exito) { reservas.pop_back(); return r; }
        return {true, id + " creada"};
    }
};

// Imprime el resultado de una operación. Recibe: el número de la operación y su Resultado.
void mostrar(int n, const Resultado& r) {
    std::cout << n << ". " << (r.exito ? "ACEPTADA  " : "RECHAZADA ") << r.mensaje << "\n";
}

// Corre parte del escenario de prueba del plan.
int main() {
    Plataforma p;
    p.registrarUsuario("u1"); p.registrarUsuario("u2");
    p.registrarUsuario("u3"); p.registrarUsuario("u4");

    mostrar(1, p.publicar("a1", "u1", 180000, "Apartamento cerca al centro"));
    mostrar(2, p.publicar("a2", "u1", 260000, "Cabana con vista a la montana"));
    mostrar(3, p.publicar("a3", "u3", 150000, "Apartamento amoblado"));
    mostrar(4, p.reservar("r1", "u2", "a1", "2026-03-14"));
    mostrar(5, p.reservar("r2", "u1", "a2", "2026-03-20"));                 // R3
    mostrar(6, p.publicar("a4", "u1", 180000, "Apartamento cerca al centro")); // R4
    mostrar(7, p.publicar("a5", "u9", 90000, "Habitacion sencilla"));       // R1
    mostrar(8, p.reservar("r2", "u4", "a3", "2026-03-20"));
    return 0;
}
