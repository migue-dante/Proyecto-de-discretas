// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Implementación de Resultado. Responsable: Miguel (base).
#include "app/Resultado.h"

// Constructor. Recibe: si fue exitoso y el mensaje. Guarda ambos.
Resultado::Resultado(bool exito, const std::string& mensaje)
    : exito(exito), mensaje(mensaje) {}

// Atajo de éxito. Recibe: mensaje opcional. Devuelve: Resultado(true, mensaje).
Resultado Resultado::ok(const std::string& mensaje) {
    return Resultado(true, mensaje);
}

// Atajo de error. Recibe: el motivo. Devuelve: Resultado(false, motivo).
Resultado Resultado::error(const std::string& mensaje) {
    return Resultado(false, mensaje);
}

// Devuelve: true si la operación o regla salió bien.
bool Resultado::esExito() const { return exito; }

// Devuelve: el mensaje (o el contraejemplo si falló).
const std::string& Resultado::getMensaje() const { return mensaje; }
