// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// PlataformaOperaciones.cpp: registrar, crear, publicar, reservar, cambiar estado.
// Todas siguen el patrón "aplicar → verificar → deshacer": se agrega el elemento,
// se comprueban R1–R5 y, si alguna falla, se quita con pop_back. Así las reglas
// son invariantes: se cumplen antes y después de cada operación.
// Responsable: integrante 3.
#include "app/Plataforma.h"

// Agrega un usuario a U. Recibe: id, nombre, correo, ubicación.
// Devuelve: ok, o error si el id ya existe (id: U → ids es inyectiva).
Resultado Plataforma::registrarUsuario(const std::string& id, const std::string& nombre,
                                       const std::string& correo, const std::string& ubicacion) {
    if (existeUsuario(id)) return Resultado::error("El usuario " + id + " ya existe.");
    usuarios.push_back(Usuario(id, nombre, correo, ubicacion));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        usuarios.pop_back();
        return r;
    }
    return Resultado::ok("Usuario " + id + " (" + nombre + ") registrado.");
}

// Agrega una categoría a C. Recibe: id y nombre. Devuelve: ok o error.
Resultado Plataforma::crearCategoria(const std::string& id, const std::string& nombre) {
    if (existeCategoria(id)) return Resultado::error("La categoría " + id + " ya existe.");
    categorias.push_back(Categoria(id, nombre));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        categorias.pop_back();
        return r;
    }
    return Resultado::ok("Categoría " + id + " (" + nombre + ") creada.");
}

// Agrega un alojamiento a L. Recibe: id, anfitrión, categoría, precio, descripción.
// Devuelve: ok, o error con la regla violada (R1, R2 o R4).
Resultado Plataforma::publicarAlojamiento(const std::string& id, const std::string& idAnfitrion,
                                          const std::string& idCategoria, int precio,
                                          const std::string& descripcion) {
    if (existeAlojamiento(id)) return Resultado::error("El alojamiento " + id + " ya existe.");
    if (precio <= 0) return Resultado::error("El precio debe ser positivo (pre: L -> N+).");
    alojamientos.push_back(Alojamiento(id, idAnfitrion, idCategoria, precio, descripcion));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        alojamientos.pop_back();   // deshacer: volvemos al último estado válido
        return r;
    }
    return Resultado::ok("Alojamiento " + id + " publicado por " + idAnfitrion + ".");
}

// Agrega una reserva a R. ane(r) se toma de anf(alo(r)), así R5 se cumple.
// Recibe: id, huésped, alojamiento y fecha "AAAA-MM-DD".
// Devuelve: ok, o error (huésped o alojamiento inexistente, o R3).
Resultado Plataforma::reservar(const std::string& id, const std::string& idHuesped,
                               const std::string& idAlojamiento, const std::string& fecha) {
    if (existeReserva(id)) return Resultado::error("La reserva " + id + " ya existe.");
    if (!existeUsuario(idHuesped))
        return Resultado::error("El huésped " + idHuesped + " no está registrado (hue: R -> U).");
    const Alojamiento* l = buscarAlojamiento(idAlojamiento);
    if (l == nullptr)
        return Resultado::error("No existe el alojamiento " + idAlojamiento + " (alo: R -> L).");
    reservas.push_back(Reserva(id, idHuesped, idAlojamiento, l->getIdAnfitrion(), fecha));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        reservas.pop_back();
        return r;
    }
    return Resultado::ok("Reserva " + id + ": " + idHuesped + " reserva " + idAlojamiento +
                         " el " + fecha + ".");
}

// Cambia est(r). Solo se permite salir de PENDIENTE (a COMPLETADA o CANCELADA);
// una reserva completada o cancelada ya no cambia.
// Recibe: id de la reserva y el nuevo estado. Devuelve: ok o error.
Resultado Plataforma::cambiarEstado(const std::string& idReserva, EstadoReserva nuevo) {
    for (Reserva& r : reservas) {
        if (r.getId() == idReserva) {
            if (r.getEstado() != EstadoReserva::PENDIENTE) {
                return Resultado::error("La reserva " + idReserva + " ya está " +
                                        estadoATexto(r.getEstado()) + " y no puede cambiar.");
            }
            if (nuevo == EstadoReserva::PENDIENTE) {
                return Resultado::error("La reserva " + idReserva + " ya está pendiente.");
            }
            r.setEstado(nuevo);
            return Resultado::ok("Reserva " + idReserva + " ahora está " + estadoATexto(nuevo) + ".");
        }
    }
    return Resultado::error("No existe la reserva " + idReserva + ".");
}
