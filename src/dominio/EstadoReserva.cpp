// Implementación de estadoATexto.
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
