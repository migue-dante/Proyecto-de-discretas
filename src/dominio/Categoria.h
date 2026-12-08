// Categoria: elemento del conjunto C (Apartamento, Casa, Cabaña...).
#pragma once

#include <string>
#include "dominio/Entidad.h"

class Categoria : public Entidad {
private:
    std::string nombre;

public:
    // Crea una categoría. Recibe: id y nombre.
    Categoria(const std::string& id, const std::string& nombre);

    const std::string& getNombre() const;  // Devuelve el nombre.
};
