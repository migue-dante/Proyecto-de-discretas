// DatosEjemplo: carga el escenario de prueba del informe (sección 6) y prepara
// los intentos que deben ser rechazados (conflictos evitados).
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
