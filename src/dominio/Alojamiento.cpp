// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Alojamiento. Responsable: Miguel (base).
#include "dominio/Alojamiento.h"

Alojamiento::Alojamiento(const std::string& id, const std::string& idAnfitrion,
                         const std::string& idCategoria, int precio,
                         const std::string& descripcion)
    : Entidad(id), idAnfitrion(idAnfitrion), idCategoria(idCategoria),
      precio(precio), descripcion(descripcion) {}

const std::string& Alojamiento::getIdAnfitrion() const { return idAnfitrion; }
const std::string& Alojamiento::getIdCategoria() const { return idCategoria; }
int Alojamiento::getPrecio() const { return precio; }
const std::string& Alojamiento::getDescripcion() const { return descripcion; }
