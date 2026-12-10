// Implementación de Resultado.
#include "app/Resultado.h"

// Guarda si salió bien y el mensaje.
Resultado::Resultado(bool exito, const std::string& mensaje)
    : exito(exito), mensaje(mensaje) {}

// Crea un resultado exitoso con el mensaje que le pasen.
Resultado Resultado::ok(const std::string& mensaje) {
    return Resultado(true, mensaje);
}

// Crea un resultado fallido con el motivo.
Resultado Resultado::error(const std::string& mensaje) {
    return Resultado(false, mensaje);
}

// Devuelve true si la operación o la regla salió bien.
bool Resultado::esExito() const { return exito; }

// Devuelve el mensaje; si falló, ahí va el contraejemplo.
const std::string& Resultado::getMensaje() const { return mensaje; }
