// Implementación de Reserva.
#include "dominio/Reserva.h"

// Guarda id, huésped, alojamiento, anfitrión y fecha. Toda reserva nace
// pendiente; después se puede pasar a completada o cancelada.
Reserva::Reserva(const std::string& id, const std::string& idHuesped,
                 const std::string& idAlojamiento, const std::string& idAnfitrion,
                 const std::string& fecha)
    : Entidad(id), idHuesped(idHuesped), idAlojamiento(idAlojamiento),
      idAnfitrion(idAnfitrion), fecha(fecha), estado(EstadoReserva::PENDIENTE) {}

// hue(r): devuelve el id del huésped.
const std::string& Reserva::getIdHuesped() const { return idHuesped; }

// alo(r): devuelve el id del alojamiento.
const std::string& Reserva::getIdAlojamiento() const { return idAlojamiento; }

// ane(r): devuelve el id del anfitrión.
const std::string& Reserva::getIdAnfitrion() const { return idAnfitrion; }

// fec(r): devuelve la fecha en formato "AAAA-MM-DD".
const std::string& Reserva::getFecha() const { return fecha; }

// est(r): devuelve el estado actual.
EstadoReserva Reserva::getEstado() const { return estado; }

// Cambia el estado por el que recibe.
void Reserva::setEstado(EstadoReserva nuevo) { estado = nuevo; }
