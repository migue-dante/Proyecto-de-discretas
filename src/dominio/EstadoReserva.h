// EstadoReserva: el conjunto E = {pendiente, completada, cancelada}.
#pragma once

#include <string>

enum class EstadoReserva {
    PENDIENTE,
    COMPLETADA,
    CANCELADA
};

// Convierte un estado a texto para mostrarlo.
// Recibe: un estado. Devuelve: "pendiente", "completada" o "cancelada".
std::string estadoATexto(EstadoReserva estado);
