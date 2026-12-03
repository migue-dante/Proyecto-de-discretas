// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Entidad. Responsable: Miguel (base).
#include "dominio/Entidad.h"

// Constructor. Recibe: el id. Lo guarda.
Entidad::Entidad(const std::string& id) : id(id) {}

// Devuelve: el id que identifica al elemento.
const std::string& Entidad::getId() const {
    return id;
}
