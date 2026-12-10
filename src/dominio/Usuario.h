// Usuario: cada objeto es un elemento del conjunto U.
// No hicimos clases Anfitrion ni Huesped porque un mismo usuario puede ser las
// dos cosas. Los conjuntos A y H los calcula Plataforma a partir de los datos.
#pragma once

#include <string>
#include "dominio/Entidad.h"

class Usuario : public Entidad {
private:
    std::string nombre;
    std::string correo;
    std::string ubicacion;

public:
    // Crea el usuario con su id, nombre, correo y ubicación (la ciudad).
    Usuario(const std::string& id, const std::string& nombre,
            const std::string& correo, const std::string& ubicacion);

    const std::string& getNombre() const;     // el nombre completo
    const std::string& getCorreo() const;     // el correo
    const std::string& getUbicacion() const;  // la ciudad
};
