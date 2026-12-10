// Alojamiento: cada objeto es un elemento del conjunto L.
// Sus atributos son las funciones del modelo evaluadas en este alojamiento:
//   anf(l) = getIdAnfitrion(),  cat(l) = getIdCategoria(),
//   pre(l) = getPrecio(),       des(l) = getDescripcion().
// Decidimos guardar los ids del anfitrión y de la categoría, y no punteros a
// esos objetos. Así puede llegar un id que no existe en U o en C, y las reglas
// R1 y R2 tienen algo real que revisar.
#pragma once

#include <string>
#include "dominio/Entidad.h"

class Alojamiento : public Entidad {
private:
    std::string idAnfitrion;
    std::string idCategoria;
    int precio;               // pesos por noche; tiene que ser positivo
    std::string descripcion;

public:
    // Crea el alojamiento con su id, el id del anfitrión, el id de la
    // categoría, el precio por noche y la descripción.
    Alojamiento(const std::string& id, const std::string& idAnfitrion,
                const std::string& idCategoria, int precio,
                const std::string& descripcion);

    const std::string& getIdAnfitrion() const;  // anf(l)
    const std::string& getIdCategoria() const;  // cat(l)
    int getPrecio() const;                      // pre(l)
    const std::string& getDescripcion() const;  // des(l)
};
