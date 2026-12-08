// PlataformaReglas.cpp: las reglas R1–R6 escritas como cuantificadores.
// Cada ∀ es un bucle que se detiene en el primer contraejemplo: así se ve que
// ¬∀x P(x) ≡ ∃x ¬P(x), y el mensaje de error ES ese x.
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

// R6: ∀r1, r2 ∈ R: (alo(r1) = alo(r2) ∧ fec(r1) = fec(r2) ∧ est(r1) ≠ cancelada
//     ∧ est(r2) ≠ cancelada) → r1 = r2.
// Un alojamiento no puede tener dos reservas activas el mismo día. Una reserva
// cancelada libera el día, por eso no cuenta. Igual que en R4, se recorren los
// pares i < j. Devuelve: ok, o error con las dos reservas que chocan.
Resultado Plataforma::verificarSinDobleReserva() const {
    int n = static_cast<int>(reservas.size());
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            const Reserva& a = reservas[i];
            const Reserva& b = reservas[j];
            if (a.getIdAlojamiento() == b.getIdAlojamiento() && a.getFecha() == b.getFecha() &&
                a.getEstado() != EstadoReserva::CANCELADA &&
                b.getEstado() != EstadoReserva::CANCELADA) {
                return Resultado::error("R6: " + a.getId() + " y " + b.getId() + " reservan " +
                                        a.getIdAlojamiento() + " el mismo día (" + a.getFecha() + ").");
            }
        }
    }
    return Resultado::ok("R6 se cumple.");
}

// R1 ∧ R2 ∧ R3 ∧ R4 ∧ R5 ∧ R6. Como el && de C++, se corta en la primera falsa.
// Devuelve: el primer error que encuentre, u ok si se cumplen las seis.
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
    r = verificarSinDobleReserva();
    if (!r.esExito()) return r;
    return Resultado::ok("Se cumplen R1, R2, R3, R4, R5 y R6.");
}
