// Menu: la parte de consola. Muestra las opciones, lee lo que escribe el
// usuario y le pide las cosas a Plataforma. Decidimos que esta fuera la única
// clase con std::cin y std::cout, para que el modelo no dependa de la pantalla.
#pragma once

#include <string>
#include "app/Plataforma.h"
#include "app/Resultado.h"

class Menu {
private:
    Plataforma& plataforma; // referencia: trabajamos sobre la misma plataforma, sin copiarla

    // Muestra la pregunta y lee la línea completa, con espacios incluidos.
    std::string leerTexto(const std::string& pregunta);

    // Muestra la pregunta y lee un entero positivo. Acepta puntos de miles
    // (180.000) y vuelve a preguntar si escriben letras.
    int leerEntero(const std::string& pregunta);

    // Imprime un Resultado como "[OK] ..." o "[RECHAZADO] ...".
    void mostrar(const Resultado& r);

    void mostrarUsuarios();        // tabla de U
    void mostrarAlojamientos();    // tabla de L con anf, cat, pre y des
    void mostrarReservas();        // tabla de R con hue, alo, ane, fec y est
    void mostrarConjuntos();       // U, A, H, C, L, R y sus propiedades
    void mostrarFunciones();       // anf, cat, hue, alo, ane y sus propiedades
    void mostrarRelaciones();      // Publica y SeHospedóCon y sus propiedades
    void mostrarReglas();          // R1 a R6 una por una
    void probarConflictos();       // los intentos que tienen que ser rechazados
    void registrarUsuario();       // estas cuatro piden los datos y llaman a la plataforma
    void publicarAlojamiento();
    void reservar();
    void cambiarEstado();

public:
    // Crea el menú sobre la plataforma que recibe.
    explicit Menu(Plataforma& p);

    // El ciclo principal: muestra las opciones, lee una, la ejecuta y repite hasta que eligen 0.
    void ejecutar();
};
