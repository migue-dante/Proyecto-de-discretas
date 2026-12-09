// Implementación de Categoria.
#include "dominio/Categoria.h"

// Constructor. Recibe: id y nombre de la categoría.
Categoria::Categoria(const std::string& id, const std::string& nombre)
    : Entidad(id), nombre(nombre) {}

// Devuelve: el nombre de la categoría.
const std::string& Categoria::getNombre() const { return nombre; }
