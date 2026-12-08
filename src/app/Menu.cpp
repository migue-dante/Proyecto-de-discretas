// Menu.cpp: menú de consola de la simulación.
#include "app/Menu.h"
#include <iostream>
#include "app/DatosEjemplo.h"

// Devuelve "sí" o "no" según el valor. Recibe: un booleano.
static std::string siNo(bool v) { return v ? "sí" : "no"; }

// Guarda la referencia a la plataforma. Recibe: la plataforma.
Menu::Menu(Plataforma& p) : plataforma(p) {}

// Muestra la pregunta y lee una línea completa (con espacios).
// Recibe: la pregunta. Devuelve: lo que escribió el usuario.
std::string Menu::leerTexto(const std::string& pregunta) {
    std::cout << pregunta;
    std::string texto;
    std::getline(std::cin >> std::ws, texto);
    return texto;
}

// Muestra la pregunta y lee la línea completa como un entero positivo. Los
// puntos y espacios se toman como separadores de miles ("180.000" = 180000);
// cualquier otro carácter hace repetir la pregunta. Se leen como mucho 9
// dígitos para que el número quepa en un int.
// Recibe: la pregunta. Devuelve: el número leído (o 0 si se acabó la entrada).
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

// Imprime el resultado de una operación. Recibe: el resultado.
void Menu::mostrar(const Resultado& r) {
    std::cout << (r.esExito() ? "  [OK] " : "  [RECHAZADO] ") << r.getMensaje() << "\n";
}

// Lista los usuarios con sus atributos.
void Menu::mostrarUsuarios() {
    std::cout << "\nUsuarios (U):\n";
    for (const Usuario& u : plataforma.getUsuarios()) {
        std::cout << "  " << u.getId() << "  " << u.getNombre() << " · " << u.getCorreo()
                  << " · " << u.getUbicacion() << "\n";
    }
}

// Lista los alojamientos con anf(l), cat(l), pre(l) y des(l).
void Menu::mostrarAlojamientos() {
    std::cout << "\nAlojamientos (L):\n";
    for (const Alojamiento& l : plataforma.getAlojamientos()) {
        const Categoria* c = plataforma.buscarCategoria(l.getIdCategoria());
        std::cout << "  " << l.getId() << "  anfitrión " << l.getIdAnfitrion() << " · "
                  << (c != nullptr ? c->getNombre() : l.getIdCategoria()) << " · $"
                  << l.getPrecio() << "/noche · " << l.getDescripcion() << "\n";
    }
}

// Lista las reservas como tuplas (hue, alo, ane, fec, est).
void Menu::mostrarReservas() {
    std::cout << "\nReservas (R) como tuplas (huésped, alojamiento, anfitrión, fecha, estado):\n";
    for (const Reserva& r : plataforma.getReservas()) {
        std::cout << "  " << r.getId() << " = (" << r.getIdHuesped() << ", "
                  << r.getIdAlojamiento() << ", " << r.getIdAnfitrion() << ", " << r.getFecha()
                  << ", " << estadoATexto(r.getEstado()) << ")\n";
    }
}

// Muestra los conjuntos por extensión y sus propiedades (criterios 1 y 2).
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

// Muestra las funciones del modelo y si son totales, inyectivas o sobreyectivas.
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
    // Dos funciones son iguales si tienen los mismos pares: mismo tamaño y
    // cada par de ane está en la compuesta.
    bool iguales = compuesta.cardinalidad() == ane.cardinalidad();
    for (const auto& par : ane.getPares()) {
        if (!compuesta.contiene(par.first, par.second)) iguales = false;
    }
    std::cout << "  ¿ane = anf ∘ alo? (R5 con composición): " << siNo(iguales) << "\n";
}

// Muestra las relaciones del modelo y sus propiedades.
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

// Verifica cada regla por separado y muestra su resultado.
void Menu::mostrarReglas() {
    std::cout << "\nReglas de integridad:\n";
    mostrar(plataforma.verificarAnfitrionRegistrado());
    mostrar(plataforma.verificarCategoriaUnica());
    mostrar(plataforma.verificarNoAutoReserva());
    mostrar(plataforma.verificarSinDuplicados());
    mostrar(plataforma.verificarCoherenciaReserva());
    mostrar(plataforma.verificarSinDobleReserva());
}

// Ejecuta los intentos prohibidos del escenario y muestra por qué se rechazan.
void Menu::probarConflictos() {
    std::cout << "\nConflictos evitados:\n";
    for (const auto& intento : DatosEjemplo::probarConflictos(plataforma)) {
        std::cout << "  Intento: " << intento.first << "\n  ";
        mostrar(intento.second);
    }
}

// Pide los datos de un usuario y lo registra.
void Menu::registrarUsuario() {
    std::string id = leerTexto("  id (ej. u10): ");
    std::string nombre = leerTexto("  nombre: ");
    std::string correo = leerTexto("  correo: ");
    std::string ubicacion = leerTexto("  ubicación: ");
    mostrar(plataforma.registrarUsuario(id, nombre, correo, ubicacion));
}

// Pide los datos de un alojamiento y lo publica.
void Menu::publicarAlojamiento() {
    std::string id = leerTexto("  id (ej. l6): ");
    std::string anf = leerTexto("  id del anfitrión: ");
    std::string cat = leerTexto("  id de la categoría (c1-c5): ");
    int precio = leerEntero("  precio por noche: ");
    std::string des = leerTexto("  descripción: ");
    mostrar(plataforma.publicarAlojamiento(id, anf, cat, precio, des));
}

// Pide los datos de una reserva y la registra.
void Menu::reservar() {
    std::string id = leerTexto("  id (ej. r8): ");
    std::string hue = leerTexto("  id del huésped: ");
    std::string alo = leerTexto("  id del alojamiento: ");
    std::string fecha = leerTexto("  fecha (AAAA-MM-DD): ");
    mostrar(plataforma.reservar(id, hue, alo, fecha));
}

// Pide una reserva y el nuevo estado, y lo cambia. Solo acepta 1 o 2: si se
// escribe otra cosa, vuelve a preguntar.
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

// Ciclo principal del menú: muestra opciones y ejecuta la elegida hasta salir.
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
