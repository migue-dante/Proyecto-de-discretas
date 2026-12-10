// Menu.cpp: el menú de consola de la simulación.
#include "app/Menu.h"
#include <iostream>
#include "app/DatosEjemplo.h"

// Pequeña ayuda para imprimir "sí" o "no" en vez de 1 o 0.
static std::string siNo(bool v) { return v ? "sí" : "no"; }

// Guarda la referencia a la plataforma.
Menu::Menu(Plataforma& p) : plataforma(p) {}

// Muestra la pregunta y lee la línea completa con getline, porque cin >> se
// corta en el primer espacio y los nombres y descripciones tienen espacios.
// Devuelve lo que escribió el usuario.
std::string Menu::leerTexto(const std::string& pregunta) {
    std::cout << pregunta;
    std::string texto;
    std::getline(std::cin >> std::ws, texto);
    return texto;
}

// Muestra la pregunta y lee la línea como un entero positivo. Los puntos y
// espacios los tomamos como separadores de miles, porque en Colombia se
// escribe "180.000"; cualquier otro carácter hace repetir la pregunta.
// Leemos máximo 9 dígitos para que el número quepa en un int.
// Devuelve el número leído, o 0 si se acabó la entrada.
int Menu::leerEntero(const std::string& pregunta) {
    while (true) {
        std::cout << pregunta;
        std::string linea;
        if (!std::getline(std::cin, linea)) return 0;
        std::string digitos;
        bool valido = true;
        for (char c : linea) {
            if (c >= '0' && c <= '9') digitos += c;
            else if (c != '.' && c != ' ' && c != '\r') valido = false;
        }
        if (valido && !digitos.empty() && digitos.size() <= 9) return std::stoi(digitos);
        std::cout << "  Escribe un número entero, sin letras (por ejemplo 180000 o 180.000).\n";
    }
}

// Imprime el resultado de una operación con [OK] o [RECHAZADO] adelante.
void Menu::mostrar(const Resultado& r) {
    std::cout << (r.esExito() ? "  [OK] " : "  [RECHAZADO] ") << r.getMensaje() << "\n";
}

// Opción 1: lista los usuarios con sus datos.
void Menu::mostrarUsuarios() {
    std::cout << "\nUsuarios (U):\n";
    for (const Usuario& u : plataforma.getUsuarios()) {
        std::cout << "  " << u.getId() << "  " << u.getNombre() << " · " << u.getCorreo()
                  << " · " << u.getUbicacion() << "\n";
    }
}

// Opción 2: lista los alojamientos con anfitrión, categoría, precio y descripción.
void Menu::mostrarAlojamientos() {
    std::cout << "\nAlojamientos (L):\n";
    for (const Alojamiento& l : plataforma.getAlojamientos()) {
        const Categoria* c = plataforma.buscarCategoria(l.getIdCategoria());
        std::cout << "  " << l.getId() << "  anfitrión " << l.getIdAnfitrion() << " · "
                  << (c != nullptr ? c->getNombre() : l.getIdCategoria()) << " · $"
                  << l.getPrecio() << "/noche · " << l.getDescripcion() << "\n";
    }
}

// Opción 3: lista las reservas como tuplas (huésped, alojamiento, anfitrión, fecha, estado).
void Menu::mostrarReservas() {
    std::cout << "\nReservas (R) como tuplas (huésped, alojamiento, anfitrión, fecha, estado):\n";
    for (const Reserva& r : plataforma.getReservas()) {
        std::cout << "  " << r.getId() << " = (" << r.getIdHuesped() << ", "
                  << r.getIdAlojamiento() << ", " << r.getIdAnfitrion() << ", " << r.getFecha()
                  << ", " << estadoATexto(r.getEstado()) << ")\n";
    }
}

// Opción 4: muestra los conjuntos por extensión y revisa sus propiedades.
void Menu::mostrarConjuntos() {
    Conjunto U = plataforma.conjuntoUsuarios();
    Conjunto A = plataforma.anfitriones();
    Conjunto H = plataforma.huespedes();
    std::cout << "\nConjuntos:\n";
    std::cout << "  U = " << U.aTexto() << "   |U| = " << U.cardinalidad() << "\n";
    std::cout << "  A = " << A.aTexto() << "   (anfitriones)\n";
    std::cout << "  H = " << H.aTexto() << "   (huéspedes)\n";
    std::cout << "  C = " << plataforma.conjuntoCategorias().aTexto() << "\n";
    std::cout << "  L = " << plataforma.conjuntoAlojamientos().aTexto() << "\n";
    std::cout << "  R = " << plataforma.conjuntoReservas().aTexto() << "\n";
    std::cout << "Propiedades:\n";
    std::cout << "  A ⊆ U: " << siNo(A.esSubconjuntoDe(U)) << "\n";
    std::cout << "  H ⊆ U: " << siNo(H.esSubconjuntoDe(U)) << "\n";
    std::cout << "  A ∩ H = " << A.interseccion(H).aTexto() << "  (son anfitriones y huéspedes)\n";
    std::cout << "  U − (A ∪ H) = " << U.diferencia(A.unir(H)).aTexto() << "  (usuarios inactivos)\n";
    std::cout << "  |A| ≤ |L|: " << siNo(A.cardinalidad() <= plataforma.conjuntoAlojamientos().cardinalidad()) << "\n";
}

// Opción 5: muestra las funciones y si son totales, inyectivas o sobreyectivas.
void Menu::mostrarFunciones() {
    Conjunto U = plataforma.conjuntoUsuarios();
    Conjunto L = plataforma.conjuntoAlojamientos();
    Conjunto R = plataforma.conjuntoReservas();
    Funcion anf = plataforma.funcionAnfitrion();
    Funcion cat = plataforma.funcionCategoria();
    Funcion hue = plataforma.funcionHuesped();
    Funcion alo = plataforma.funcionAlojamiento();
    Funcion ane = plataforma.funcionAnfitrionReserva();
    std::cout << "\nFunciones:\n";
    std::cout << "  anf: L → U = " << anf.aTexto() << "\n";
    std::cout << "     total: " << siNo(anf.esTotal(L)) << " · inyectiva: " << siNo(anf.esInyectiva())
              << " · sobreyectiva sobre U: " << siNo(anf.esSobreyectiva(U))
              << " · sobreyectiva sobre A: " << siNo(anf.esSobreyectiva(plataforma.anfitriones())) << "\n";
    std::cout << "  cat: L → C = " << cat.aTexto() << "\n";
    std::cout << "     total: " << siNo(cat.esTotal(L)) << " · inyectiva: " << siNo(cat.esInyectiva()) << "\n";
    std::cout << "  hue: R → U = " << hue.aTexto() << "\n";
    std::cout << "     total: " << siNo(hue.esTotal(R)) << " · sobreyectiva sobre H: "
              << siNo(hue.esSobreyectiva(plataforma.huespedes())) << "\n";
    std::cout << "  alo: R → L = " << alo.aTexto() << "\n";
    std::cout << "  ane: R → U = " << ane.aTexto() << "\n";
    Funcion compuesta = anf.compuestaCon(alo);
    std::cout << "  anf ∘ alo = " << compuesta.aTexto() << "\n";
    // Para ver si ane y anf ∘ alo son la misma función comparamos sus pares:
    // tienen que tener el mismo tamaño y cada par de ane tiene que estar en la otra.
    bool iguales = compuesta.cardinalidad() == ane.cardinalidad();
    for (const auto& par : ane.getPares()) {
        if (!compuesta.contiene(par.first, par.second)) iguales = false;
    }
    std::cout << "  ¿ane = anf ∘ alo? (R5 con composición): " << siNo(iguales) << "\n";
}

// Opción 6: muestra las relaciones y sus propiedades.
void Menu::mostrarRelaciones() {
    Relacion publica = plataforma.relacionPublica();
    Relacion seHospedo = plataforma.relacionSeHospedoCon();
    std::cout << "\nRelaciones:\n";
    std::cout << "  Publica ⊆ U × L = " << publica.aTexto() << "\n";
    std::cout << "     ¿es función de U en L?: " << siNo(publica.esFuncion())
              << " (un anfitrión puede tener varios alojamientos)\n";
    std::cout << "  SeHospedóCon ⊆ U × U = " << seHospedo.aTexto() << "\n";
    std::cout << "     irreflexiva: " << siNo(seHospedo.esIrreflexiva())
              << " · simétrica: " << siNo(seHospedo.esSimetrica())
              << " · antisimétrica: " << siNo(seHospedo.esAntisimetrica())
              << " · transitiva: " << siNo(seHospedo.esTransitiva()) << "\n";
}

// Opción 7: revisa cada regla por separado y muestra si se cumple.
void Menu::mostrarReglas() {
    std::cout << "\nReglas de integridad:\n";
    mostrar(plataforma.verificarAnfitrionRegistrado());
    mostrar(plataforma.verificarCategoriaUnica());
    mostrar(plataforma.verificarNoAutoReserva());
    mostrar(plataforma.verificarSinDuplicados());
    mostrar(plataforma.verificarCoherenciaReserva());
    mostrar(plataforma.verificarSinDobleReserva());
}

// Opción 8: hace los intentos prohibidos y muestra por qué se rechazó cada uno.
void Menu::probarConflictos() {
    std::cout << "\nConflictos evitados:\n";
    for (const auto& intento : DatosEjemplo::probarConflictos(plataforma)) {
        std::cout << "  Intento: " << intento.first << "\n  ";
        mostrar(intento.second);
    }
}

// Opción 9: pide los datos de un usuario y lo registra.
void Menu::registrarUsuario() {
    std::string id = leerTexto("  id (ej. u10): ");
    std::string nombre = leerTexto("  nombre: ");
    std::string correo = leerTexto("  correo: ");
    std::string ubicacion = leerTexto("  ubicación: ");
    mostrar(plataforma.registrarUsuario(id, nombre, correo, ubicacion));
}

// Opción 10: pide los datos de un alojamiento y lo publica.
void Menu::publicarAlojamiento() {
    std::string id = leerTexto("  id (ej. l6): ");
    std::string anf = leerTexto("  id del anfitrión: ");
    std::string cat = leerTexto("  id de la categoría (c1-c5): ");
    int precio = leerEntero("  precio por noche: ");
    std::string des = leerTexto("  descripción: ");
    mostrar(plataforma.publicarAlojamiento(id, anf, cat, precio, des));
}

// Opción 11: pide los datos de una reserva y la registra.
void Menu::reservar() {
    std::string id = leerTexto("  id (ej. r8): ");
    std::string hue = leerTexto("  id del huésped: ");
    std::string alo = leerTexto("  id del alojamiento: ");
    std::string fecha = leerTexto("  fecha (AAAA-MM-DD): ");
    mostrar(plataforma.reservar(id, hue, alo, fecha));
}

// Opción 12: pide la reserva y el nuevo estado. Solo aceptamos 1 o 2; si
// escriben otra cosa, volvemos a preguntar.
void Menu::cambiarEstado() {
    std::string id = leerTexto("  id de la reserva: ");
    int op = leerEntero("  nuevo estado (1 = completada, 2 = cancelada): ");
    while (op != 1 && op != 2) {
        if (std::cin.eof()) return;
        std::cout << "  Escribe 1 o 2.\n";
        op = leerEntero("  nuevo estado (1 = completada, 2 = cancelada): ");
    }
    EstadoReserva nuevo = (op == 1) ? EstadoReserva::COMPLETADA : EstadoReserva::CANCELADA;
    mostrar(plataforma.cambiarEstado(id, nuevo));
}

// El ciclo del menú: muestra las opciones y ejecuta la elegida hasta que escriban 0.
void Menu::ejecutar() {
    std::cout << "=== Plataforma tipo Airbnb · Matemáticas Discretas I · Grupo 52 ===\n";
    while (true) {
        std::cout << "\n 1. Ver usuarios          2. Ver alojamientos     3. Ver reservas\n"
                  << " 4. Ver conjuntos         5. Ver funciones        6. Ver relaciones\n"
                  << " 7. Verificar reglas      8. Probar conflictos\n"
                  << " 9. Registrar usuario    10. Publicar alojamiento\n"
                  << "11. Reservar             12. Cambiar estado de una reserva\n"
                  << " 0. Salir\n";
        int op = leerEntero("Opción: ");
        switch (op) {
            case 1:  mostrarUsuarios(); break;
            case 2:  mostrarAlojamientos(); break;
            case 3:  mostrarReservas(); break;
            case 4:  mostrarConjuntos(); break;
            case 5:  mostrarFunciones(); break;
            case 6:  mostrarRelaciones(); break;
            case 7:  mostrarReglas(); break;
            case 8:  probarConflictos(); break;
            case 9:  registrarUsuario(); break;
            case 10: publicarAlojamiento(); break;
            case 11: reservar(); break;
            case 12: cambiarEstado(); break;
            case 0:  std::cout << "Hasta luego.\n"; return;
            default: std::cout << "  Opción no válida.\n";
        }
    }
}
