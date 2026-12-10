// Implementación de estadoATexto.
#include "dominio/EstadoReserva.h"

// Con un switch le damos a cada estado su nombre para mostrarlo.
// El return del final solo está para que el compilador no se queje.
std::string estadoATexto(EstadoReserva estado) {
    switch (estado) {
        case EstadoReserva::PENDIENTE:  return "pendiente";
        case EstadoReserva::COMPLETADA: return "completada";
        case EstadoReserva::CANCELADA:  return "cancelada";
    }
    return "desconocido";
}
