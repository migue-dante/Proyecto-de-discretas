// Integrante1: PrimerNombre SegundoApellido – código1
// Integrante2: PrimerNombre SegundoApellido – código2
// Integrante3: PrimerNombre SegundoApellido – código3
// Integrante4: PrimerNombre SegundoApellido – código4
// Docente: Luis Germán Toro Pareja
// Número de grupo: 52
// Proyecto Final
//
// main: punto de entrada. Crea la plataforma, carga los datos de ejemplo y
// abre el menú. Responsable: Miguel (base).
#include "app/DatosEjemplo.h"
#include "app/Menu.h"
#include "app/Plataforma.h"

// Arranca el programa. Devuelve: 0 si terminó bien.
int main() {
    Plataforma plataforma;
    DatosEjemplo::cargar(plataforma);
    Menu menu(plataforma);
    menu.ejecutar();
    return 0;
}
