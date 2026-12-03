// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// PlataformaReglas.cpp: las reglas R1–R5 escritas como cuantificadores.
// Cada ∀ es un bucle que se detiene en el primer contraejemplo: así se ve que
// ¬∀x P(x) ≡ ∃x ¬P(x), y el mensaje de error ES ese x. Responsable: integrante 3.
#include "app/Plataforma.h"

// R1: ∀l ∈ L: anf(l) ∈ U. Todo alojamiento tiene un anfitrión registrado.
// Devuelve: ok, o error con el alojamiento cuyo anfitrión no está en U.
Resultado Plataforma::verificarAnfitrionRegistrado() const {
    for (const Alojamiento& l : alojamientos) {
        if (!existeUsuario(l.getIdAnfitrion())) {
            return Resultado::error("R1: el anfitrión " + l.getIdAnfitrion() + " de " +
                                    l.getId() + " no está registrado.");
        }
    }
    return Resultado::ok("R1 se cumple.");
}

// R2: ∀l ∈ L: cat(l) ∈ C. Todo alojamiento pertenece a una categoría existente.
// Devuelve: ok, o error con el alojamiento cuya categoría no está en C.
Resultado Plataforma::verificarCategoriaUnica() const {
    for (const Alojamiento& l : alojamientos) {
        if (!existeCategoria(l.getIdCategoria())) {
            return Resultado::error("R2: la categoría " + l.getIdCategoria() + " de " +
                                    l.getId() + " no existe.");
        }
    }
    return Resultado::ok("R2 se cumple.");
}

// R3: ∀r ∈ R: hue(r) ≠ ane(r). Nadie reserva su propio alojamiento.
// Devuelve: ok, o error con la reserva donde huésped y anfitrión coinciden.
Resultado Plataforma::verificarNoAutoReserva() const {
    for (const Reserva& r : reservas) {
        if (r.getIdHuesped() == r.getIdAnfitrion()) {
            return Resultado::error("R3: en " + r.getId() + " el usuario " + r.getIdHuesped() +
                                    " intenta reservar su propio alojamiento.");
        }
    }
    return Resultado::ok("R3 se cumple.");
}

// R4: ∀l1, l2 ∈ L: (anf(l1) = anf(l2) ∧ pre(l1) = pre(l2) ∧ des(l1) = des(l2)) → l1 = l2.
// Es decir, l ↦ (anf(l), pre(l), des(l)) es inyectiva. Se recorren los pares
// i < j (cada pareja una sola vez). Devuelve: ok, o error con los dos repetidos.
Resultado Plataforma::verificarSinDuplicados() const {
    int n = static_cast<int>(alojamientos.size());
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            const Alojamiento& a = alojamientos[i];
            const Alojamiento& b = alojamientos[j];
            if (a.getIdAnfitrion() == b.getIdAnfitrion() && a.getPrecio() == b.getPrecio() &&
                a.getDescripcion() == b.getDescripcion()) {
                return Resultado::error("R4: " + a.getId() + " y " + b.getId() +
                                        " tienen el mismo anfitrión, precio y descripción.");
            }
        }
    }
    return Resultado::ok("R4 se cumple.");
}

// R5: ∀r ∈ R: ane(r) = anf(alo(r)). El anfitrión guardado en la reserva es el
// dueño del alojamiento reservado. Devuelve: ok, o error con la reserva incoherente.
Resultado Plataforma::verificarCoherenciaReserva() const {
    for (const Reserva& r : reservas) {
        const Alojamiento* l = buscarAlojamiento(r.getIdAlojamiento());
        if (l == nullptr || l->getIdAnfitrion() != r.getIdAnfitrion()) {
            return Resultado::error("R5: la reserva " + r.getId() +
                                    " no coincide con el anfitrión de " + r.getIdAlojamiento() + ".");
        }
    }
    return Resultado::ok("R5 se cumple.");
}

// R1 ∧ R2 ∧ R3 ∧ R4 ∧ R5. Como el && de C++, se corta en la primera falsa.
// Devuelve: el primer error que encuentre, u ok si se cumplen las cinco.
Resultado Plataforma::verificarReglas() const {
    Resultado r = verificarAnfitrionRegistrado();
    if (!r.esExito()) return r;
    r = verificarCategoriaUnica();
    if (!r.esExito()) return r;
    r = verificarNoAutoReserva();
    if (!r.esExito()) return r;
    r = verificarSinDuplicados();
    if (!r.esExito()) return r;
    r = verificarCoherenciaReserva();
    if (!r.esExito()) return r;
    return Resultado::ok("Se cumplen R1, R2, R3, R4 y R5.");
}
