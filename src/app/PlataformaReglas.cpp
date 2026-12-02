// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// PlataformaReglas.cpp: las reglas R1–R5 escritas como cuantificadores (bucles).
// Responsable: integrante 3.
//
// VERSIÓN PROVISIONAL: todas devuelven ok. El integrante 3 escribe cada regla
// como un ∀ (bucle que corta en el primer contraejemplo).
#include "app/Plataforma.h"

// R1: ∀l ∈ L: anf(l) ∈ U. Devuelve: ok o el alojamiento que la viola.
Resultado Plataforma::verificarAnfitrionRegistrado() const {
    // TODO(integrante 3)
    return Resultado::ok();
}

// R2: ∀l ∈ L: cat(l) ∈ C. Devuelve: ok o el alojamiento que la viola.
Resultado Plataforma::verificarCategoriaUnica() const {
    // TODO(integrante 3)
    return Resultado::ok();
}

// R3: ∀r ∈ R: hue(r) ≠ ane(r). Devuelve: ok o la reserva que la viola.
Resultado Plataforma::verificarNoAutoReserva() const {
    // TODO(integrante 3)
    return Resultado::ok();
}

// R4: no hay dos alojamientos con igual (anf, pre, des). Devuelve: ok o el par repetido.
Resultado Plataforma::verificarSinDuplicados() const {
    // TODO(integrante 3)
    return Resultado::ok();
}

// R5: ∀r ∈ R: ane(r) = anf(alo(r)). Devuelve: ok o la reserva que la viola.
Resultado Plataforma::verificarCoherenciaReserva() const {
    // TODO(integrante 3)
    return Resultado::ok();
}

// R1 ∧ R2 ∧ R3 ∧ R4 ∧ R5: devuelve el primer error que encuentre, u ok.
Resultado Plataforma::verificarReglas() const {
    // TODO(integrante 3): llamar a las cinco en orden y cortar en el primer error.
    return Resultado::ok();
}
