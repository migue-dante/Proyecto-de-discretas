// EstadoReserva: el conjunto E = {pendiente, completada, cancelada}.
// Usamos un enum class porque E tiene exactamente estos tres elementos y así
// el compilador no deja poner un estado que no exista.
#pragma once

#include <string>

enum class EstadoReserva {
    PENDIENTE,
    COMPLETADA,
    CANCELADA
};

// Pasa un estado a texto para mostrarlo en pantalla: "pendiente",
// "completada" o "cancelada".
std::string estadoATexto(EstadoReserva estado);
