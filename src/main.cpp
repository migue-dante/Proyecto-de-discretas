// main: aquí arranca el programa. Crea la plataforma, carga el ejemplo y abre
// el menú.
#include "app/DatosEjemplo.h"
#include "app/Menu.h"
#include "app/Plataforma.h"
#ifdef _WIN32
#include <windows.h>
#endif

// Devuelve 0 cuando el usuario sale del menú.
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);  // ponemos la consola de Windows en UTF-8 para ver tildes y ∈, ∪, ⊆
    SetConsoleCP(65001);        // y también para poder escribir tildes
#endif
    Plataforma plataforma;
    DatosEjemplo::cargar(plataforma);
    Menu menu(plataforma);
    menu.ejecutar();
    return 0;
}
