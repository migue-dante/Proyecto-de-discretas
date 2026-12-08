// Implementación de Usuario.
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
