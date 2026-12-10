// DatosEjemplo.cpp: el ejemplo que usamos en el informe. Lo armamos para pasar
// los mínimos del enunciado (6 huéspedes, 3 anfitriones, 4 alojamientos) y
// para tener conflictos que mostrar. Los nombres y ciudades son inventados.
#include "app/DatosEjemplo.h"

// Carga el ejemplo usando las mismas operaciones del menú, así que estos datos
// también pasan por las reglas. Todas deberían ser aceptadas.
void DatosEjemplo::cargar(Plataforma& p) {
    // U: usuarios. u1, u3 y u5 van a ser los anfitriones.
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

    // L: alojamientos (anfitrión, categoría, precio por noche en pesos, descripción).
    p.publicarAlojamiento("l1", "u1", "c1", 180000, "Apartamento de dos habitaciones cerca al centro");
    p.publicarAlojamiento("l2", "u1", "c3", 260000, "Cabaña con vista a la montaña y zona de asados");
    p.publicarAlojamiento("l3", "u3", "c1", 150000, "Apartamento amoblado con wifi y parqueadero");
    p.publicarAlojamiento("l4", "u5", "c5", 450000, "Finca con piscina para grupos de hasta 12 personas");
    p.publicarAlojamiento("l5", "u5", "c4", 70000, "Habitación privada cerca a la universidad");

    // R: reservas. Pusimos a u3 a reservar para que sea anfitriona y huésped a la vez.
    p.reservar("r1", "u2", "l1", "2026-12-14");
    p.reservar("r2", "u4", "l3", "2026-12-20");
    p.reservar("r3", "u6", "l4", "2026-12-24");
    p.reservar("r4", "u7", "l2", "2026-12-27");
    p.reservar("r5", "u8", "l5", "2027-01-05");
    p.reservar("r6", "u9", "l1", "2027-01-10");
    p.reservar("r7", "u3", "l4", "2027-01-15");

    // Cambiamos dos estados para que en el ejemplo aparezcan los tres.
    p.cambiarEstado("r1", EstadoReserva::COMPLETADA);
    p.cambiarEstado("r3", EstadoReserva::CANCELADA);
}

// Intenta siete operaciones prohibidas; todas tienen que ser rechazadas y la
// plataforma queda igual que antes. Usamos ids de la serie 90 (r90, l90, u90...)
// para que no choquen con lo que creemos a mano en la demostración.
// Devuelve la lista de pares (qué se intentó, qué respondió el sistema).
std::vector<std::pair<std::string, Resultado>> DatosEjemplo::probarConflictos(Plataforma& p) {
    std::vector<std::pair<std::string, Resultado>> lista;
    lista.push_back(std::make_pair(
        std::string("u1 intenta reservar su propia cabaña l2"),
        p.reservar("r90", "u1", "l2", "2027-02-01")));
    lista.push_back(std::make_pair(
        std::string("u1 publica otra vez el apartamento de l1 (mismo precio y descripción)"),
        p.publicarAlojamiento("l90", "u1", "c1", 180000, "Apartamento de dos habitaciones cerca al centro")));
    lista.push_back(std::make_pair(
        std::string("u90 (no registrado) intenta publicar una casa"),
        p.publicarAlojamiento("l91", "u90", "c2", 300000, "Casa campestre")));
    lista.push_back(std::make_pair(
        std::string("u2 publica con la categoría c9, que no existe"),
        p.publicarAlojamiento("l92", "u2", "c9", 90000, "Glamping")));
    lista.push_back(std::make_pair(
        std::string("u8 intenta reservar l3 el 2026-12-20, día que ya tiene r2"),
        p.reservar("r91", "u8", "l3", "2026-12-20")));
    lista.push_back(std::make_pair(
        std::string("u91 (no registrado) intenta reservar l3"),
        p.reservar("r92", "u91", "l3", "2027-02-10")));
    lista.push_back(std::make_pair(
        std::string("Volver a cambiar r1, que ya está completada"),
        p.cambiarEstado("r1", EstadoReserva::CANCELADA)));
    return lista;
}
