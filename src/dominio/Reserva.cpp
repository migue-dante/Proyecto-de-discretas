// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Reserva. Responsable: Miguel (base).
#include "dominio/Reserva.h"

Reserva::Reserva(const std::string& id, const std::string& idHuesped,
                 const std::string& idAlojamiento, const std::string& idAnfitrion,
                 const std::string& fecha)
    : Entidad(id), idHuesped(idHuesped), idAlojamiento(idAlojamiento),
      idAnfitrion(idAnfitrion), fecha(fecha), estado(EstadoReserva::PENDIENTE) {}

const std::string& Reserva::getIdHuesped() const { return idHuesped; }
const std::string& Reserva::getIdAlojamiento() const { return idAlojamiento; }
const std::string& Reserva::getIdAnfitrion() const { return idAnfitrion; }
const std::string& Reserva::getFecha() const { return fecha; }
EstadoReserva Reserva::getEstado() const { return estado; }
void Reserva::setEstado(EstadoReserva nuevo) { estado = nuevo; }
