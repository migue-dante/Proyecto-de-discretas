// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Usuario. Responsable: Miguel (base).
#include "dominio/Usuario.h"

// Constructor. Recibe: id, nombre, correo y ubicación.
Usuario::Usuario(const std::string& id, const std::string& nombre,
                 const std::string& correo, const std::string& ubicacion)
    : Entidad(id), nombre(nombre), correo(correo), ubicacion(ubicacion) {}

// Devuelve: el nombre.
const std::string& Usuario::getNombre() const { return nombre; }

// Devuelve: el correo.
const std::string& Usuario::getCorreo() const { return correo; }

// Devuelve: la ubicación.
const std::string& Usuario::getUbicacion() const { return ubicacion; }
