// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Menu.cpp. Responsable: integrante 4.
//
// VERSIÓN PROVISIONAL: solo muestra los conjuntos. El integrante 4 hace el
// menú completo (registrar, publicar, reservar, ver reglas, ver vistas, salir).
#include "app/Menu.h"
#include <iostream>

// Guarda la referencia a la plataforma. Recibe: la plataforma.
Menu::Menu(Plataforma& p) : plataforma(p) {}

// Muestra el estado actual. TODO(integrante 4): ciclo con opciones.
void Menu::ejecutar() {
    std::cout << "=== Plataforma tipo Airbnb (Discretas I, grupo 52) ===\n";
    std::cout << "U = " << plataforma.conjuntoUsuarios().aTexto() << "\n";
    std::cout << "C = " << plataforma.conjuntoCategorias().aTexto() << "\n";
    std::cout << "L = " << plataforma.conjuntoAlojamientos().aTexto() << "\n";
    std::cout << "R = " << plataforma.conjuntoReservas().aTexto() << "\n";
    std::cout << "(Menú completo pendiente: integrante 4)\n";
}
