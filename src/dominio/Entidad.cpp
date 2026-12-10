// Implementación de Entidad.
#include "dominio/Entidad.h"

// Guarda el id que recibe.
Entidad::Entidad(const std::string& id) : id(id) {}

// Devuelve el id que identifica al elemento.
const std::string& Entidad::getId() const {
    return id;
}
