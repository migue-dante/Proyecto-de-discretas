// Implementación de Reserva.
#include "dominio/Reserva.h"

// Constructor. Recibe: id, huésped, alojamiento, anfitrión y fecha.
// Toda reserva nace en estado PENDIENTE.
Reserva::Reserva(const std::string& id, const std::string& idHuesped,
                 const std::string& idAlojamiento, const std::string& idAnfitrion,
                 const std::string& fecha)
    : Entidad(id), idHuesped(idHuesped), idAlojamiento(idAlojamiento),
      idAnfitrion(idAnfitrion), fecha(fecha), estado(EstadoReserva::PENDIENTE) {}

// hue(r). Devuelve: el id del huésped.
const std::string& Reserva::getIdHuesped() const { return idHuesped; }

// alo(r). Devuelve: el id del alojamiento.
const std::string& Reserva::getIdAlojamiento() const { return idAlojamiento; }

// ane(r). Devuelve: el id del anfitrión.
const std::string& Reserva::getIdAnfitrion() const { return idAnfitrion; }

// fec(r). Devuelve: la fecha "AAAA-MM-DD".
const std::string& Reserva::getFecha() const { return fecha; }

// est(r). Devuelve: el estado actual.
EstadoReserva Reserva::getEstado() const { return estado; }

// Cambia est(r). Recibe: el nuevo estado.
void Reserva::setEstado(EstadoReserva nuevo) { estado = nuevo; }
