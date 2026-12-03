// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// DatosEjemplo.cpp. Responsable: integrante 4.
//
// VERSIÓN PROVISIONAL: unos pocos datos para probar. El integrante 4 pone el
// escenario completo del plan (incluidos los casos que deben fallar).
#include "app/DatosEjemplo.h"

// Llena la plataforma con datos mínimos. Recibe: la plataforma.
void DatosEjemplo::cargar(Plataforma& p) {
    // TODO(integrante 4): escenario completo.
    p.registrarUsuario("u1", "Ana", "ana@correo.com", "Cali");
    p.registrarUsuario("u2", "Beto", "beto@correo.com", "Bogotá");
    p.crearCategoria("c1", "Apartamento");
    p.publicarAlojamiento("l1", "u1", "c1", 120000, "Apto cerca al río");
    p.reservar("r1", "u2", "l1", "2026-12-15");
}
