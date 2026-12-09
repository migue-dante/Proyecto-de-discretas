// Implementación de Alojamiento.
#include "dominio/Alojamiento.h"

// Constructor. Recibe: id, anfitrión, categoría, precio y descripción.
Alojamiento::Alojamiento(const std::string& id, const std::string& idAnfitrion,
                         const std::string& idCategoria, int precio,
                         const std::string& descripcion)
    : Entidad(id), idAnfitrion(idAnfitrion), idCategoria(idCategoria),
      precio(precio), descripcion(descripcion) {}

// anf(l). Devuelve: el id del anfitrión.
const std::string& Alojamiento::getIdAnfitrion() const { return idAnfitrion; }

// cat(l). Devuelve: el id de la categoría.
const std::string& Alojamiento::getIdCategoria() const { return idCategoria; }

// pre(l). Devuelve: el precio por noche.
int Alojamiento::getPrecio() const { return precio; }

// des(l). Devuelve: la descripción.
const std::string& Alojamiento::getDescripcion() const { return descripcion; }
