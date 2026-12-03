// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de estadoATexto. Responsable: Miguel (base).
#include "dominio/EstadoReserva.h"

// Función E → textos. Recibe: un estado. Devuelve: su nombre legible.
std::string estadoATexto(EstadoReserva estado) {
    switch (estado) {
        case EstadoReserva::PENDIENTE:  return "pendiente";
        case EstadoReserva::COMPLETADA: return "completada";
        case EstadoReserva::CANCELADA:  return "cancelada";
    }
    return "desconocido";
}
