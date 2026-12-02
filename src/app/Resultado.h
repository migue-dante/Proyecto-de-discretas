// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// Resultado: lo que devuelve cada operación y cada regla.
// Dice si salió bien y, si no, por qué (el contraejemplo de la regla violada).
// Responsable: Miguel (base).
#pragma once

#include <string>

class Resultado {
private:
    bool exito;
    std::string mensaje;

public:
    // Crea un resultado. Recibe: si fue exitoso y un mensaje explicativo.
    Resultado(bool exito, const std::string& mensaje);

    // Atajo para un resultado exitoso. Recibe: mensaje (opcional).
    static Resultado ok(const std::string& mensaje = "");

    // Atajo para un resultado fallido. Recibe: el motivo.
    static Resultado error(const std::string& mensaje);

    bool esExito() const;                  // true si salió bien.
    const std::string& getMensaje() const; // el mensaje o el motivo.
};
