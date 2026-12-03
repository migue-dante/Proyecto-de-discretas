// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Usuario: elemento del conjunto U.
// Un usuario puede ser anfitrión y huésped a la vez, por eso NO hay clases
// Anfitrion ni Huesped: los conjuntos A y H se calculan en Plataforma.
// Responsable: Miguel (base).
#pragma once

#include <string>
#include "dominio/Entidad.h"

class Usuario : public Entidad {
private:
    std::string nombre;
    std::string correo;
    std::string ubicacion;

public:
    // Crea un usuario. Recibe: id, nombre, correo y ubicación (ciudad).
    Usuario(const std::string& id, const std::string& nombre,
            const std::string& correo, const std::string& ubicacion);

    const std::string& getNombre() const;     // Devuelve el nombre.
    const std::string& getCorreo() const;     // Devuelve el correo.
    const std::string& getUbicacion() const;  // Devuelve la ubicación.
};
