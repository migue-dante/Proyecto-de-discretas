// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Categoria: elemento del conjunto C (Apartamento, Casa, Cabaña...).
// Responsable: Miguel (base).
#pragma once

#include <string>
#include "dominio/Entidad.h"

class Categoria : public Entidad {
private:
    std::string nombre;

public:
    // Crea una categoría. Recibe: id y nombre.
    Categoria(const std::string& id, const std::string& nombre);

    const std::string& getNombre() const;  // Devuelve el nombre.
};
