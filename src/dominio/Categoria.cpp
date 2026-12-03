// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Categoria. Responsable: Miguel (base).
#include "dominio/Categoria.h"

// Constructor. Recibe: id y nombre de la categoría.
Categoria::Categoria(const std::string& id, const std::string& nombre)
    : Entidad(id), nombre(nombre) {}

// Devuelve: el nombre de la categoría.
const std::string& Categoria::getNombre() const { return nombre; }
