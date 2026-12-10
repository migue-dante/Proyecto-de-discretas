// Implementación de Alojamiento.
#include "dominio/Alojamiento.h"

// Guarda los datos que recibe: id, anfitrión, categoría, precio y descripción.
// Aquí no validamos nada; eso lo hace Plataforma antes de crear el alojamiento.
Alojamiento::Alojamiento(const std::string& id, const std::string& idAnfitrion,
                         const std::string& idCategoria, int precio,
                         const std::string& descripcion)
    : Entidad(id), idAnfitrion(idAnfitrion), idCategoria(idCategoria),
      precio(precio), descripcion(descripcion) {}

// anf(l): devuelve el id del anfitrión.
const std::string& Alojamiento::getIdAnfitrion() const { return idAnfitrion; }

// cat(l): devuelve el id de la categoría.
const std::string& Alojamiento::getIdCategoria() const { return idCategoria; }

// pre(l): devuelve el precio por noche.
int Alojamiento::getPrecio() const { return precio; }

// des(l): devuelve la descripción.
const std::string& Alojamiento::getDescripcion() const { return descripcion; }
