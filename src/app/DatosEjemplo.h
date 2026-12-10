// DatosEjemplo: los datos del ejemplo del informe y los intentos que el
// sistema tiene que rechazar (los conflictos evitados de la opción 8).
#pragma once

#include <string>
#include <utility>
#include <vector>
#include "app/Plataforma.h"
#include "app/Resultado.h"

class DatosEjemplo {
public:
    // Llena la plataforma con nuestro ejemplo: 9 usuarios (3 anfitriones y
    // 7 huéspedes), 5 categorías, 5 alojamientos y 7 reservas.
    static void cargar(Plataforma& p);

    // Intenta las operaciones que rompen alguna regla sobre la plataforma ya
    // cargada. Devuelve una lista de pares (qué se intentó, qué respondió el sistema).
    static std::vector<std::pair<std::string, Resultado>> probarConflictos(Plataforma& p);
};
