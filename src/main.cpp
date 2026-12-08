// main: punto de entrada. Crea la plataforma, carga los datos de ejemplo y
// abre el menú.
#include "app/DatosEjemplo.h"
#include "app/Menu.h"
#include "app/Plataforma.h"
#ifdef _WIN32
#include <windows.h>
#endif

// Arranca el programa. Devuelve: 0 si terminó bien.
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);  // consola en UTF-8 para ver tildes y ∈, ∪, ⊆
    SetConsoleCP(65001);        // y para leer tildes
#endif
    Plataforma plataforma;
    DatosEjemplo::cargar(plataforma);
    Menu menu(plataforma);
    menu.ejecutar();
    return 0;
}
