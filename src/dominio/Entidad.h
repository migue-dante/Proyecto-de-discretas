// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Entidad: clase base de todo lo que tiene identificador en el sistema
// (usuarios, categorías, alojamientos y reservas).
// Responsable: Miguel (base).
#pragma once

#include <string>

class Entidad {
protected:
    std::string id;   // identificador único: "u1", "c1", "a1", "r1"...

public:
    // Crea la entidad con su identificador.
    // Recibe: id. Devuelve: nada (constructor).
    explicit Entidad(const std::string& id);

    // Devuelve el identificador de la entidad.
    const std::string& getId() const;
};
