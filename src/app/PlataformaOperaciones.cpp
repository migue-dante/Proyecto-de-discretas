// PlataformaOperaciones.cpp: registrar, crear, publicar, reservar, cambiar estado.
// Todas siguen el patrón "aplicar → verificar → deshacer": se agrega el elemento,
// se comprueban R1–R6 y, si alguna falla, se quita con pop_back. Así las reglas
// son invariantes: se cumplen antes y después de cada operación.
// Antes de agregar se revisan los datos de entrada (prefijo del id, correo y
// fecha), para que nunca entre a los conjuntos algo mal escrito.
#include "app/Plataforma.h"

// ¿El id empieza por la letra de su conjunto (u, c, l o r) y trae algo después?
// Así U, C, L y R nunca comparten elementos: son disjuntos dos a dos.
// Recibe: el id y la letra. Devuelve: true si cumple.
static bool tienePrefijo(const std::string& id, char letra) {
    return id.size() >= 2 && id[0] == letra;
}

// ¿El correo tiene la forma texto@texto? Recibe: el correo.
// Devuelve: true si hay una '@' que no está ni al principio ni al final.
static bool esCorreoValido(const std::string& correo) {
    std::string::size_type arroba = correo.find('@');
    return arroba != std::string::npos && arroba > 0 && arroba + 1 < correo.size();
}

// ¿El año es bisiesto? (a divisible por 4 ∧ a no divisible por 100) ∨ a divisible por 400.
// Recibe: el año. Devuelve: true si febrero tiene 29 días.
static bool esBisiesto(int anio) {
    return (anio % 4 == 0 && anio % 100 != 0) || anio % 400 == 0;
}

// ¿El texto es una fecha válida "AAAA-MM-DD", es decir, un elemento de F?
// Revisa el formato (10 caracteres, guiones en las posiciones 4 y 7 y dígitos en
// el resto), que el mes esté entre 1 y 12 y que el día exista en ese mes.
// Recibe: el texto. Devuelve: true si es una fecha válida.
static bool esFechaValida(const std::string& f) {
    if (f.size() != 10 || f[4] != '-' || f[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (f[i] < '0' || f[i] > '9') return false;
    }
    int anio = std::stoi(f.substr(0, 4));
    int mes = std::stoi(f.substr(5, 2));
    int dia = std::stoi(f.substr(8, 2));
    if (mes < 1 || mes > 12) return false;
    const int diasDelMes[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maximo = diasDelMes[mes - 1];
    if (mes == 2 && esBisiesto(anio)) maximo = 29;
    return dia >= 1 && dia <= maximo;
}

// Agrega un usuario a U. Recibe: id, nombre, correo, ubicación.
// Devuelve: ok, o error si el id no empieza por 'u', si ya existe (id: U → ids
// es inyectiva), si el correo no es válido o si otro usuario ya lo usa.
Resultado Plataforma::registrarUsuario(const std::string& id, const std::string& nombre,
                                       const std::string& correo, const std::string& ubicacion) {
    if (!tienePrefijo(id, 'u'))
        return Resultado::error("El id de un usuario debe empezar por 'u' (U, C, L y R son disjuntos).");
    if (existeUsuario(id)) return Resultado::error("El usuario " + id + " ya existe.");
    if (!esCorreoValido(correo))
        return Resultado::error("El correo " + correo + " no es válido (debe tener la forma nombre@dominio).");
    for (const Usuario& u : usuarios) {
        if (u.getCorreo() == correo)
            return Resultado::error("El correo " + correo + " ya lo usa " + u.getId() +
                                    " (dos usuarios no comparten correo).");
    }
    usuarios.push_back(Usuario(id, nombre, correo, ubicacion));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        usuarios.pop_back();
        return r;
    }
    return Resultado::ok("Usuario " + id + " (" + nombre + ") registrado.");
}

// Agrega una categoría a C. Recibe: id y nombre.
// Devuelve: ok, o error si el id no empieza por 'c' o ya existe.
Resultado Plataforma::crearCategoria(const std::string& id, const std::string& nombre) {
    if (!tienePrefijo(id, 'c'))
        return Resultado::error("El id de una categoría debe empezar por 'c' (U, C, L y R son disjuntos).");
    if (existeCategoria(id)) return Resultado::error("La categoría " + id + " ya existe.");
    categorias.push_back(Categoria(id, nombre));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        categorias.pop_back();
        return r;
    }
    return Resultado::ok("Categoría " + id + " (" + nombre + ") creada.");
}

// Agrega un alojamiento a L. Recibe: id, anfitrión, categoría, precio, descripción.
// Devuelve: ok, o error si el id no empieza por 'l', ya existe o el precio no es
// positivo, o con la regla violada (R1, R2 o R4).
Resultado Plataforma::publicarAlojamiento(const std::string& id, const std::string& idAnfitrion,
                                          const std::string& idCategoria, int precio,
                                          const std::string& descripcion) {
    if (!tienePrefijo(id, 'l'))
        return Resultado::error("El id de un alojamiento debe empezar por 'l' (U, C, L y R son disjuntos).");
    if (existeAlojamiento(id)) return Resultado::error("El alojamiento " + id + " ya existe.");
    if (precio <= 0) return Resultado::error("El precio debe ser positivo (pre: L -> N+).");
    alojamientos.push_back(Alojamiento(id, idAnfitrion, idCategoria, precio, descripcion));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        alojamientos.pop_back();   // deshacer: volvemos al último estado válido
        return r;
    }
    return Resultado::ok("Alojamiento " + id + " publicado por " + idAnfitrion + ".");
}

// Agrega una reserva a R. ane(r) se toma de anf(alo(r)), así R5 se cumple.
// Recibe: id, huésped, alojamiento y fecha "AAAA-MM-DD".
// Devuelve: ok, o error (id sin 'r', huésped o alojamiento inexistente, fecha
// inválida, o la regla violada: R3 o R6).
Resultado Plataforma::reservar(const std::string& id, const std::string& idHuesped,
                               const std::string& idAlojamiento, const std::string& fecha) {
    if (!tienePrefijo(id, 'r'))
        return Resultado::error("El id de una reserva debe empezar por 'r' (U, C, L y R son disjuntos).");
    if (existeReserva(id)) return Resultado::error("La reserva " + id + " ya existe.");
    if (!existeUsuario(idHuesped))
        return Resultado::error("El huésped " + idHuesped + " no está registrado (hue: R -> U).");
    const Alojamiento* l = buscarAlojamiento(idAlojamiento);
    if (l == nullptr)
        return Resultado::error("No existe el alojamiento " + idAlojamiento + " (alo: R -> L).");
    if (!esFechaValida(fecha))
        return Resultado::error("La fecha " + fecha + " no es válida: usa AAAA-MM-DD (fec: R -> F).");
    reservas.push_back(Reserva(id, idHuesped, idAlojamiento, l->getIdAnfitrion(), fecha));
    Resultado r = verificarReglas();
    if (!r.esExito()) {
        reservas.pop_back();
        return r;
    }
    return Resultado::ok("Reserva " + id + ": " + idHuesped + " reserva " + idAlojamiento +
                         " el " + fecha + ".");
}

// Cambia est(r). Solo se permite salir de PENDIENTE (a COMPLETADA o CANCELADA);
// una reserva completada o cancelada ya no cambia.
// Recibe: id de la reserva y el nuevo estado. Devuelve: ok o error.
Resultado Plataforma::cambiarEstado(const std::string& idReserva, EstadoReserva nuevo) {
    for (Reserva& r : reservas) {
        if (r.getId() == idReserva) {
            if (r.getEstado() != EstadoReserva::PENDIENTE) {
                return Resultado::error("La reserva " + idReserva + " ya está " +
                                        estadoATexto(r.getEstado()) + " y no puede cambiar.");
            }
            if (nuevo == EstadoReserva::PENDIENTE) {
                return Resultado::error("La reserva " + idReserva + " ya está pendiente.");
            }
            r.setEstado(nuevo);
            return Resultado::ok("Reserva " + idReserva + " ahora está " + estadoATexto(nuevo) + ".");
        }
    }
    return Resultado::error("No existe la reserva " + idReserva + ".");
}
