// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// DatosEjemplo: carga el escenario de prueba del informe (sección 6) y prepara
// los intentos que deben ser rechazados (conflictos evitados).
// Responsable: integrante 4.
#pragma once

#include <string>
#include <utility>
#include <vector>
#include "app/Plataforma.h"
#include "app/Resultado.h"

class DatosEjemplo {
public:
    // Llena la plataforma con el escenario válido: 9 usuarios (3 anfitriones y
    // 7 huéspedes), 5 categorías, 5 alojamientos y 7 reservas. Recibe: la plataforma.
    static void cargar(Plataforma& p);

    // Intenta las operaciones que violan alguna regla. Recibe: la plataforma ya cargada.
    // Devuelve: una lista de (descripción del intento, resultado obtenido).
    static std::vector<std::pair<std::string, Resultado>> probarConflictos(Plataforma& p);
};
