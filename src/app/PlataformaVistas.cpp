// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// PlataformaVistas.cpp: A, H y las funciones/relaciones del modelo, construidas
// a partir de los datos guardados. Así el programa puede mostrar el modelo
// matemático tal como está en el informe. Responsable: integrante 2.
#include "app/Plataforma.h"

// A = {u ∈ U | ∃l ∈ L: anf(l) = u}. Es la imagen de anf.
// Devuelve: el conjunto de anfitriones.
Conjunto Plataforma::anfitriones() const {
    return funcionAnfitrion().imagen();
}

// H = {u ∈ U | ∃r ∈ R: hue(r) = u}. Es la imagen de hue.
// Devuelve: el conjunto de huéspedes.
Conjunto Plataforma::huespedes() const {
    return funcionHuesped().imagen();
}

// anf: L → U, con un par (l, anf(l)) por alojamiento. Devuelve: la función.
Funcion Plataforma::funcionAnfitrion() const {
    Funcion f;
    for (const Alojamiento& l : alojamientos) f.agregar(l.getId(), l.getIdAnfitrion());
    return f;
}

// cat: L → C, con un par (l, cat(l)) por alojamiento. Devuelve: la función.
Funcion Plataforma::funcionCategoria() const {
    Funcion f;
    for (const Alojamiento& l : alojamientos) f.agregar(l.getId(), l.getIdCategoria());
    return f;
}

// hue: R → U, con un par (r, hue(r)) por reserva. Devuelve: la función.
Funcion Plataforma::funcionHuesped() const {
    Funcion f;
    for (const Reserva& r : reservas) f.agregar(r.getId(), r.getIdHuesped());
    return f;
}

// alo: R → L, con un par (r, alo(r)) por reserva. Devuelve: la función.
Funcion Plataforma::funcionAlojamiento() const {
    Funcion f;
    for (const Reserva& r : reservas) f.agregar(r.getId(), r.getIdAlojamiento());
    return f;
}

// ane: R → U, con un par (r, ane(r)) por reserva. Devuelve: la función.
Funcion Plataforma::funcionAnfitrionReserva() const {
    Funcion f;
    for (const Reserva& r : reservas) f.agregar(r.getId(), r.getIdAnfitrion());
    return f;
}

// Publica = {(u, l) | anf(l) = u} ⊆ U × L. Es anf leída al revés.
// Devuelve: la relación.
Relacion Plataforma::relacionPublica() const {
    Relacion p;
    for (const Alojamiento& l : alojamientos) p.agregar(l.getIdAnfitrion(), l.getId());
    return p;
}

// SeHospedóCon = {(hue(r), ane(r)) | r ∈ R} ⊆ U × U. Por R3 es irreflexiva.
// Devuelve: la relación.
Relacion Plataforma::relacionSeHospedoCon() const {
    Relacion s;
    for (const Reserva& r : reservas) s.agregar(r.getIdHuesped(), r.getIdAnfitrion());
    return s;
}
