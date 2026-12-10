// PlataformaReglas.cpp: las reglas R1 a R6 del informe.
// Cada regla es un "para todo", así que la escribimos como un for que recorre
// el conjunto. Si un elemento no cumple, paramos ahí y lo devolvemos en el
// mensaje de error: ese elemento es el contraejemplo (la negación de un
// "para todo" es un "existe uno que no cumple").
#include "app/Plataforma.h"

// R1: ∀l ∈ L: anf(l) ∈ U. El anfitrión de todo alojamiento es un usuario
// registrado. Devuelve ok, o el error con el alojamiento cuyo anfitrión no está en U.
Resultado Plataforma::verificarAnfitrionRegistrado() const {
    for (const Alojamiento& l : alojamientos) {
        if (!existeUsuario(l.getIdAnfitrion())) {
            return Resultado::error("R1: el anfitrión " + l.getIdAnfitrion() + " de " +
                                    l.getId() + " no está registrado.");
        }
    }
    return Resultado::ok("R1 se cumple.");
}

// R2: ∀l ∈ L: cat(l) ∈ C. Todo alojamiento está en una categoría que existe.
// Que sea una sola ya lo garantiza que cada alojamiento guarda un solo id de
// categoría. Devuelve ok, o el error con el alojamiento cuya categoría no está en C.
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
// Devuelve ok, o el error con la reserva en la que huésped y anfitrión son el mismo.
Resultado Plataforma::verificarNoAutoReserva() const {
    for (const Reserva& r : reservas) {
        if (r.getIdHuesped() == r.getIdAnfitrion()) {
            return Resultado::error("R3: en " + r.getId() + " el usuario " + r.getIdHuesped() +
                                    " intenta reservar su propio alojamiento.");
        }
    }
    return Resultado::ok("R3 se cumple.");
}

// R4: un anfitrión no puede publicar dos veces el mismo alojamiento con igual
// precio y descripción. Si dos alojamientos coinciden en anfitrión, precio y
// descripción, tienen que ser el mismo.
// Comparamos cada pareja con dos for. El segundo empieza en i + 1 para no
// comparar un alojamiento consigo mismo y no revisar dos veces la misma pareja.
// Devuelve ok, o el error con los dos alojamientos repetidos.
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

// R5: ∀r ∈ R: ane(r) = anf(alo(r)). El anfitrión que quedó guardado en la
// reserva tiene que ser el dueño del alojamiento reservado. Desde el menú no se
// puede romper porque reservar() calcula el anfitrión, pero la dejamos por si
// algún día los datos llegan de otro lado. Devuelve ok, o el error con la reserva.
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

// R6: un alojamiento no puede tener dos reservas activas el mismo día.
// Las canceladas no cuentan, porque al cancelar el día queda libre otra vez.
// Recorremos las parejas igual que en R4 (j empieza en i + 1).
// Devuelve ok, o el error con las dos reservas que chocan.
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

// Las seis reglas juntas: R1 ∧ R2 ∧ R3 ∧ R4 ∧ R5 ∧ R6. Igual que el && de C++,
// apenas una sale falsa paramos y devolvemos ese error. Si pasan las seis, ok.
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
