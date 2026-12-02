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

Resultado::Resultado(bool exito, const std::string& mensaje)
    : exito(exito), mensaje(mensaje) {}

Resultado Resultado::ok(const std::string& mensaje) {
    return Resultado(true, mensaje);
}

Resultado Resultado::error(const std::string& mensaje) {
    return Resultado(false, mensaje);
}

bool Resultado::esExito() const { return exito; }
const std::string& Resultado::getMensaje() const { return mensaje; }
