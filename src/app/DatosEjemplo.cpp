// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// DatosEjemplo.cpp: el escenario del informe. Cumple los mínimos del enunciado
// (6 huéspedes, 3 anfitriones, 4 alojamientos) y deja ejemplos de conflictos.
// Responsable: integrante 4.
#include "app/DatosEjemplo.h"

// Carga el escenario válido. Todas estas operaciones deben ser aceptadas.
// Recibe: la plataforma.
void DatosEjemplo::cargar(Plataforma& p) {
    // U: usuarios (u1, u3 y u5 serán anfitriones).
    p.registrarUsuario("u1", "Mariana Ospina Cardona", "mariana.ospina@ejemplo.com", "Tuluá");
    p.registrarUsuario("u2", "Santiago Quintero Rivas", "santiago.quintero@ejemplo.com", "Cali");
    p.registrarUsuario("u3", "Valentina Mejía Ortiz", "valentina.mejia@ejemplo.com", "Buga");
    p.registrarUsuario("u4", "Andrés Felipe Cuéllar Parra", "andres.cuellar@ejemplo.com", "Palmira");
    p.registrarUsuario("u5", "Camilo Restrepo Lozano", "camilo.restrepo@ejemplo.com", "Cartago");
    p.registrarUsuario("u6", "Laura Gómez Arango", "laura.gomez@ejemplo.com", "Tuluá");
    p.registrarUsuario("u7", "Julián Herrera Muñoz", "julian.herrera@ejemplo.com", "Sevilla");
    p.registrarUsuario("u8", "Daniela Rojas Vélez", "daniela.rojas@ejemplo.com", "Roldanillo");
    p.registrarUsuario("u9", "Sebastián Torres Mora", "sebastian.torres@ejemplo.com", "Zarzal");

    // C: categorías.
    p.crearCategoria("c1", "Apartamento");
    p.crearCategoria("c2", "Casa");
    p.crearCategoria("c3", "Cabaña");
    p.crearCategoria("c4", "Habitación");
    p.crearCategoria("c5", "Finca");

    // L: alojamientos (anfitrión, categoría, precio por noche en COP, descripción).
    p.publicarAlojamiento("l1", "u1", "c1", 180000, "Apartamento de dos habitaciones cerca al centro");
    p.publicarAlojamiento("l2", "u1", "c3", 260000, "Cabaña con vista a la montaña y zona de asados");
    p.publicarAlojamiento("l3", "u3", "c1", 150000, "Apartamento amoblado con wifi y parqueadero");
    p.publicarAlojamiento("l4", "u5", "c5", 450000, "Finca con piscina para grupos de hasta 12 personas");
    p.publicarAlojamiento("l5", "u5", "c4", 70000, "Habitación privada cerca a la universidad");

    // R: reservas aceptadas (u3 es anfitriona y también huésped: A ∩ H ≠ ∅).
    p.reservar("r1", "u2", "l1", "2026-12-14");
    p.reservar("r2", "u4", "l3", "2026-12-20");
    p.reservar("r3", "u6", "l4", "2026-12-24");
    p.reservar("r4", "u7", "l2", "2026-12-27");
    p.reservar("r5", "u8", "l5", "2027-01-05");
    p.reservar("r6", "u9", "l1", "2027-01-10");
    p.reservar("r7", "u3", "l4", "2027-01-15");

    // E: estados distintos de pendiente.
    p.cambiarEstado("r1", EstadoReserva::COMPLETADA);
    p.cambiarEstado("r3", EstadoReserva::CANCELADA);
}

// Intenta operaciones prohibidas; cada una debe ser rechazada y la plataforma
// queda igual que antes. Recibe: la plataforma ya cargada.
// Devuelve: lista de (qué se intentó, resultado).
std::vector<std::pair<std::string, Resultado>> DatosEjemplo::probarConflictos(Plataforma& p) {
    std::vector<std::pair<std::string, Resultado>> lista;
    lista.push_back(std::make_pair(
        std::string("u1 intenta reservar su propia cabaña l2"),
        p.reservar("r8", "u1", "l2", "2027-02-01")));
    lista.push_back(std::make_pair(
        std::string("u1 publica otra vez el apartamento de l1 (mismo precio y descripción)"),
        p.publicarAlojamiento("l6", "u1", "c1", 180000, "Apartamento de dos habitaciones cerca al centro")));
    lista.push_back(std::make_pair(
        std::string("u10 (no registrado) intenta publicar una casa"),
        p.publicarAlojamiento("l7", "u10", "c2", 300000, "Casa campestre")));
    lista.push_back(std::make_pair(
        std::string("u2 publica con la categoría c9, que no existe"),
        p.publicarAlojamiento("l8", "u2", "c9", 90000, "Glamping")));
    lista.push_back(std::make_pair(
        std::string("u20 (no registrado) intenta reservar l3"),
        p.reservar("r9", "u20", "l3", "2027-02-10")));
    lista.push_back(std::make_pair(
        std::string("Volver a cambiar r1, que ya está completada"),
        p.cambiarEstado("r1", EstadoReserva::CANCELADA)));
    return lista;
}
