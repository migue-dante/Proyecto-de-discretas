// Resultado: lo que devuelven las operaciones y las reglas.
// Lo hicimos para que Plataforma no tenga que imprimir nada: solo dice si salió
// bien y, si no, por qué (con el contraejemplo). El que imprime es el Menu.
#pragma once

#include <string>

class Resultado {
private:
    bool exito;
    std::string mensaje;

public:
    // Guarda si salió bien y el mensaje que lo explica.
    Resultado(bool exito, const std::string& mensaje);

    // Atajo para crear un resultado exitoso; el mensaje es opcional.
    static Resultado ok(const std::string& mensaje = "");

    // Atajo para crear un resultado fallido con el motivo.
    static Resultado error(const std::string& mensaje);

    bool esExito() const;                  // true si salió bien
    const std::string& getMensaje() const; // el mensaje o el motivo del error
};
