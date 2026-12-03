// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// EstadoReserva: el conjunto E = {pendiente, completada, cancelada}.
// Responsable: Miguel (base).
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
