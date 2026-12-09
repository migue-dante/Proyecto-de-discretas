// Reserva: elemento del conjunto R.
// Es la tupla (hue(r), alo(r), ane(r), fec(r), est(r)) ∈ U × L × U × F × E.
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
    // Crea una reserva en estado pendiente. Recibe: id, huésped, alojamiento,
    // anfitrión del alojamiento y fecha.
    Reserva(const std::string& id, const std::string& idHuesped,
            const std::string& idAlojamiento, const std::string& idAnfitrion,
            const std::string& fecha);

    const std::string& getIdHuesped() const;     // hue(r)
    const std::string& getIdAlojamiento() const; // alo(r)
    const std::string& getIdAnfitrion() const;   // ane(r)
    const std::string& getFecha() const;         // fec(r)
    EstadoReserva getEstado() const;             // est(r)

    // Cambia el estado de la reserva. Recibe: el nuevo estado.
    void setEstado(EstadoReserva nuevo);
};
