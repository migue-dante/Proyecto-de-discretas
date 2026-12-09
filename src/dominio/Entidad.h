// Entidad: clase base de todo lo que tiene identificador en el sistema
// (usuarios, categorías, alojamientos y reservas).
#pragma once

#include <string>

class Entidad {
protected:
    std::string id;   // identificador único: "u1", "c1", "l1", "r1"...

public:
    // Crea la entidad con su identificador.
    // Recibe: id. Devuelve: nada (constructor).
    explicit Entidad(const std::string& id);

    // Devuelve el identificador de la entidad.
    const std::string& getId() const;
};
