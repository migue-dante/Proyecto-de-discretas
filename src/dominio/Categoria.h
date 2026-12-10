// Categoria: cada objeto es un elemento del conjunto C (Apartamento, Casa, Cabaña...).
#pragma once

#include <string>
#include "dominio/Entidad.h"

class Categoria : public Entidad {
private:
    std::string nombre;

public:
    // Crea la categoría con su id y su nombre.
    Categoria(const std::string& id, const std::string& nombre);

    const std::string& getNombre() const;  // el nombre, por ejemplo "Cabaña"
};
