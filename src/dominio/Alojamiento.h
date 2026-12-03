// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Alojamiento: elemento del conjunto L.
// Cada atributo es una función del modelo evaluada en este alojamiento:
//   anf(l) = getIdAnfitrion(),  cat(l) = getIdCategoria(),
//   pre(l) = getPrecio(),       des(l) = getDescripcion().
// Guarda IDs (no punteros): así R1 y R2 son comprobaciones reales, porque
// puede llegar un id que no existe en U o en C.
// Responsable: Miguel (base).
#pragma once

#include <string>
#include "dominio/Entidad.h"

class Alojamiento : public Entidad {
private:
    std::string idAnfitrion;
    std::string idCategoria;
    int precio;               // pesos por noche, en ℕ⁺
    std::string descripcion;

public:
    // Crea un alojamiento. Recibe: id, id del anfitrión, id de la categoría,
    // precio por noche y descripción.
    Alojamiento(const std::string& id, const std::string& idAnfitrion,
                const std::string& idCategoria, int precio,
                const std::string& descripcion);

    const std::string& getIdAnfitrion() const;  // anf(l)
    const std::string& getIdCategoria() const;  // cat(l)
    int getPrecio() const;                      // pre(l)
    const std::string& getDescripcion() const;  // des(l)
};
