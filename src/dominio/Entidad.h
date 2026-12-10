// Entidad: la clase base de todo lo que tiene id en el sistema (usuarios,
// categorías, alojamientos y reservas). La hicimos para no repetir el id y su
// getter en las cuatro clases.
#pragma once

#include <string>

class Entidad {
protected:
    std::string id;   // identificador único: "u1", "c1", "l1", "r1"...

public:
    // Guarda el identificador. Es explicit para que un string suelto no se
    // convierta en Entidad sin querer.
    explicit Entidad(const std::string& id);

    // Devuelve el identificador.
    const std::string& getId() const;
};
