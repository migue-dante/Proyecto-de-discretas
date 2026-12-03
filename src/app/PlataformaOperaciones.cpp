// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// PlataformaOperaciones.cpp: registrar, crear, publicar, reservar, cambiar estado.
// Responsable: integrante 3.
//
// VERSIÓN PROVISIONAL (puesta por Miguel para que todo compile y se pueda probar):
// hoy solo agregan el elemento. El integrante 3 debe completar cada una con
// el patrón "aplicar → verificarReglas() → si falla, deshacer (pop_back)".
#include "app/Plataforma.h"

// Agrega un usuario a U. Recibe: id, nombre, correo, ubicación.
// Devuelve: ok, o error si el id ya existe.
Resultado Plataforma::registrarUsuario(const std::string& id, const std::string& nombre,
                                       const std::string& correo, const std::string& ubicacion) {
    // TODO(integrante 3): aplicar, verificar, deshacer.
    if (existeUsuario(id)) return Resultado::error("El usuario " + id + " ya existe.");
    usuarios.push_back(Usuario(id, nombre, correo, ubicacion));
    return Resultado::ok("Usuario " + id + " registrado.");
}

// Agrega una categoría a C. Recibe: id y nombre. Devuelve: ok o error.
Resultado Plataforma::crearCategoria(const std::string& id, const std::string& nombre) {
    // TODO(integrante 3): aplicar, verificar, deshacer.
    if (existeCategoria(id)) return Resultado::error("La categoría " + id + " ya existe.");
    categorias.push_back(Categoria(id, nombre));
    return Resultado::ok("Categoría " + id + " creada.");
}

// Agrega un alojamiento a L. Recibe: id, anfitrión, categoría, precio, descripción.
// Devuelve: ok o error.
Resultado Plataforma::publicarAlojamiento(const std::string& id, const std::string& idAnfitrion,
                                          const std::string& idCategoria, int precio,
                                          const std::string& descripcion) {
    // TODO(integrante 3): aplicar, verificar (R1, R2, R4), deshacer.
    if (existeAlojamiento(id)) return Resultado::error("El alojamiento " + id + " ya existe.");
    alojamientos.push_back(Alojamiento(id, idAnfitrion, idCategoria, precio, descripcion));
    return Resultado::ok("Alojamiento " + id + " publicado.");
}

// Agrega una reserva a R. El anfitrión ane(r) se copia de anf(alo(r)).
// Recibe: id, huésped, alojamiento y fecha. Devuelve: ok o error.
Resultado Plataforma::reservar(const std::string& id, const std::string& idHuesped,
                               const std::string& idAlojamiento, const std::string& fecha) {
    // TODO(integrante 3): aplicar, verificar (R3, R5), deshacer.
    if (existeReserva(id)) return Resultado::error("La reserva " + id + " ya existe.");
    const Alojamiento* l = buscarAlojamiento(idAlojamiento);
    if (l == nullptr) return Resultado::error("No existe el alojamiento " + idAlojamiento + ".");
    reservas.push_back(Reserva(id, idHuesped, idAlojamiento, l->getIdAnfitrion(), fecha));
    return Resultado::ok("Reserva " + id + " creada.");
}

// Cambia el estado de una reserva. Recibe: id de la reserva y nuevo estado.
// Devuelve: ok o error si la reserva no existe.
Resultado Plataforma::cambiarEstado(const std::string& idReserva, EstadoReserva nuevo) {
    // TODO(integrante 3): decidir qué cambios de estado se permiten.
    for (Reserva& r : reservas) {
        if (r.getId() == idReserva) {
            r.setEstado(nuevo);
            return Resultado::ok("Reserva " + idReserva + " ahora está " + estadoATexto(nuevo) + ".");
        }
    }
    return Resultado::error("No existe la reserva " + idReserva + ".");
}
