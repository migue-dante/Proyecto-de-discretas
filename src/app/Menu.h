// Menu: interfaz de consola. Muestra opciones, lee lo que escribe el usuario
// y llama a la Plataforma. Es la única clase que usa std::cin y std::cout.
#pragma once

#include <string>
#include "app/Plataforma.h"
#include "app/Resultado.h"

class Menu {
private:
    Plataforma& plataforma; // la plataforma que maneja (no la copia)

    // Lee una línea completa (permite espacios). Recibe: el texto a mostrar.
    std::string leerTexto(const std::string& pregunta);

    // Lee un entero positivo en una línea; acepta puntos de miles (180.000) y
    // repite si hay letras. Recibe: el texto a mostrar.
    int leerEntero(const std::string& pregunta);

    // Imprime un Resultado como "[OK] ..." o "[RECHAZADO] ...". Recibe: el resultado.
    void mostrar(const Resultado& r);

    void mostrarUsuarios();        // tabla de U
    void mostrarAlojamientos();    // tabla de L con anf, cat, pre y des
    void mostrarReservas();        // tabla de R con hue, alo, ane, fec y est
    void mostrarConjuntos();       // U, A, H, C, L, R y sus propiedades
    void mostrarFunciones();       // anf, cat, hue, alo, ane y sus propiedades
    void mostrarRelaciones();      // Publica y SeHospedóCon y sus propiedades
    void mostrarReglas();          // R1–R6 una por una
    void probarConflictos();       // intentos que deben ser rechazados
    void registrarUsuario();       // pide datos y llama a la plataforma
    void publicarAlojamiento();
    void reservar();
    void cambiarEstado();

public:
    // Crea el menú sobre una plataforma. Recibe: la plataforma.
    explicit Menu(Plataforma& p);

    // Ciclo principal: mostrar opciones, leer, ejecutar, repetir hasta salir.
    void ejecutar();
};
