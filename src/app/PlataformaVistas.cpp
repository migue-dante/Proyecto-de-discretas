// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// PlataformaVistas.cpp: A, H y las funciones/relaciones del modelo, construidas
// a partir de los datos guardados. Responsable: integrante 2.
//
// VERSIÓN PROVISIONAL: devuelven vacío. El integrante 2 las completa.
#include "app/Plataforma.h"

// A = {u ∈ U | ∃l ∈ L: anf(l) = u}. Devuelve: el conjunto de anfitriones.
Conjunto Plataforma::anfitriones() const {
    // TODO(integrante 2)
    return Conjunto();
}

// H = {u ∈ U | ∃r ∈ R: hue(r) = u}. Devuelve: el conjunto de huéspedes.
Conjunto Plataforma::huespedes() const {
    // TODO(integrante 2)
    return Conjunto();
}

// anf: L → U, pares (l, anf(l)). Devuelve: la función.
Funcion Plataforma::funcionAnfitrion() const {
    // TODO(integrante 2)
    return Funcion();
}

// cat: L → C, pares (l, cat(l)). Devuelve: la función.
Funcion Plataforma::funcionCategoria() const {
    // TODO(integrante 2)
    return Funcion();
}

// hue: R → U, pares (r, hue(r)). Devuelve: la función.
Funcion Plataforma::funcionHuesped() const {
    // TODO(integrante 2)
    return Funcion();
}

// alo: R → L, pares (r, alo(r)). Devuelve: la función.
Funcion Plataforma::funcionAlojamiento() const {
    // TODO(integrante 2)
    return Funcion();
}

// ane: R → U, pares (r, ane(r)). Devuelve: la función.
Funcion Plataforma::funcionAnfitrionReserva() const {
    // TODO(integrante 2)
    return Funcion();
}

// Publica = {(u, l) | anf(l) = u}. Devuelve: la relación.
Relacion Plataforma::relacionPublica() const {
    // TODO(integrante 2)
    return Relacion();
}

// SeHospedóCon = {(hue(r), ane(r)) | r ∈ R}. Devuelve: la relación.
Relacion Plataforma::relacionSeHospedoCon() const {
    // TODO(integrante 2)
    return Relacion();
}
