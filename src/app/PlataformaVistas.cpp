// PlataformaVistas.cpp: aquí armamos A, H y las funciones y relaciones del
// modelo a partir de los datos guardados. No se guardan aparte: se calculan
// cada vez, y así nunca quedan desactualizadas. Con esto el menú puede mostrar
// el modelo tal como está en el informe.
#include "app/Plataforma.h"

// A = {u ∈ U | ∃l ∈ L: anf(l) = u}. Los anfitriones son justo la imagen de
// anf, así que la calculamos así. Devuelve el conjunto de anfitriones.
Conjunto Plataforma::anfitriones() const {
    return funcionAnfitrion().imagen();
}

// H = {u ∈ U | ∃r ∈ R: hue(r) = u}. Igual que A, pero con hue.
// Devuelve el conjunto de huéspedes.
Conjunto Plataforma::huespedes() const {
    return funcionHuesped().imagen();
}

// anf: L → U. Metemos un par (l, anfitrión de l) por cada alojamiento.
Funcion Plataforma::funcionAnfitrion() const {
    Funcion f;
    for (const Alojamiento& l : alojamientos) f.agregar(l.getId(), l.getIdAnfitrion());
    return f;
}

// cat: L → C. Un par (l, categoría de l) por cada alojamiento.
Funcion Plataforma::funcionCategoria() const {
    Funcion f;
    for (const Alojamiento& l : alojamientos) f.agregar(l.getId(), l.getIdCategoria());
    return f;
}

// hue: R → U. Un par (r, huésped de r) por cada reserva.
Funcion Plataforma::funcionHuesped() const {
    Funcion f;
    for (const Reserva& r : reservas) f.agregar(r.getId(), r.getIdHuesped());
    return f;
}

// alo: R → L. Un par (r, alojamiento de r) por cada reserva.
Funcion Plataforma::funcionAlojamiento() const {
    Funcion f;
    for (const Reserva& r : reservas) f.agregar(r.getId(), r.getIdAlojamiento());
    return f;
}

// ane: R → U. Un par (r, anfitrión guardado en r) por cada reserva.
Funcion Plataforma::funcionAnfitrionReserva() const {
    Funcion f;
    for (const Reserva& r : reservas) f.agregar(r.getId(), r.getIdAnfitrion());
    return f;
}

// Publica = {(u, l) | anf(l) = u}. Es anf leída al revés: ponemos primero el
// anfitrión y después el alojamiento. No es función porque un anfitrión puede
// publicar varios alojamientos.
Relacion Plataforma::relacionPublica() const {
    Relacion p;
    for (const Alojamiento& l : alojamientos) p.agregar(l.getIdAnfitrion(), l.getId());
    return p;
}

// SeHospedóCon = {(hue(r), ane(r)) | r ∈ R}: un par (huésped, anfitrión) por
// cada reserva, también las canceladas. Por R3 nunca sale un par (u, u).
Relacion Plataforma::relacionSeHospedoCon() const {
    Relacion s;
    for (const Reserva& r : reservas) s.agregar(r.getIdHuesped(), r.getIdAnfitrion());
    return s;
}
