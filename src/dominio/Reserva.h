// Reserva: cada objeto es un elemento del conjunto R.
// La pensamos como la tupla (hue(r), alo(r), ane(r), fec(r), est(r)), que es
// un elemento de U × L × U × F × E.
#pragma once

#include <string>
#include "dominio/Entidad.h"
#include "dominio/EstadoReserva.h"

class Reserva : public Entidad {
private:
    std::string idHuesped;
    std::string idAlojamiento;
    std::string idAnfitrion;
    std::string fecha;        // "AAAA-MM-DD"
    EstadoReserva estado;

public:
    // Crea la reserva con su id, el huésped, el alojamiento, el anfitrión de
    // ese alojamiento y la fecha. Siempre arranca pendiente.
    Reserva(const std::string& id, const std::string& idHuesped,
            const std::string& idAlojamiento, const std::string& idAnfitrion,
            const std::string& fecha);

    const std::string& getIdHuesped() const;     // hue(r)
    const std::string& getIdAlojamiento() const; // alo(r)
    const std::string& getIdAnfitrion() const;   // ane(r)
    const std::string& getFecha() const;         // fec(r)
    EstadoReserva getEstado() const;             // est(r)

    // Cambia el estado. Las reglas de cuándo se puede cambiar están en
    // Plataforma::cambiarEstado, no aquí.
    void setEstado(EstadoReserva nuevo);
};
