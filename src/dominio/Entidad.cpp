// Implementación de Entidad.
#include "dominio/Entidad.h"

// Constructor. Recibe: el id. Lo guarda.
Entidad::Entidad(const std::string& id) : id(id) {}

// Devuelve: el id que identifica al elemento.
const std::string& Entidad::getId() const {
    return id;
}
