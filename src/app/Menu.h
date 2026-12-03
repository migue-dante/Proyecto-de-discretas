// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Menu: interfaz de consola. Muestra opciones, lee lo que escribe el usuario
// y llama a la Plataforma. Responsable: integrante 4.
#pragma once

#include "app/Plataforma.h"

class Menu {
private:
    Plataforma& plataforma; // la plataforma que maneja (no la copia)

public:
    // Crea el menú sobre una plataforma. Recibe: la plataforma.
    explicit Menu(Plataforma& p);

    // Ciclo principal: mostrar opciones, leer, ejecutar, repetir hasta salir.
    void ejecutar();
};
